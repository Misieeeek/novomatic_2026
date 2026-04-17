module;

#include <algorithm>
#include <cmath>
#include <random>
#include <unordered_map>
#include <vector>

module AutoLayout.Layout;

import AutoLayout.Graph;
import AutoLayout.Vec2;
import AutoLayout.Node;

namespace autol {

void ForceDirectedLayout::initializePositions(Graph& graph,
                                              const LayoutConfig& config) {
  std::mt19937 rng(42);
  float cx = config.canvasWidth / 2.0f;
  float cy = config.canvasHeight / 2.0f;
  float radius = std::min(config.canvasWidth, config.canvasHeight) * 0.35f;

  auto& nodes = graph.getNodesMut();
  float angleStep = 2.0f * 3.14159265f / static_cast<float>(nodes.size());

  std::uniform_real_distribution<float> jitter(-20.0f, 20.0f);
  for (std::size_t i = 0; i < nodes.size(); ++i) {
    float angle = angleStep * static_cast<float>(i);
    float x = cx + radius * std::cos(angle) + jitter(rng);
    float y = cy + radius * std::sin(angle) + jitter(rng);
    nodes[i].setPosition({x, y});
  }
}

Vec2 ForceDirectedLayout::computeRepulsion(const Node& a, const Node& b,
                                           float k) const {
  Vec2 delta = a.getPosition() - b.getPosition();
  float dist = std::max(delta.length(), 1.0f);
  float force = (k * k) / dist;
  return delta.normalized() * force;
}

Vec2 ForceDirectedLayout::computeAttraction(const Node& from, const Node& to,
                                            float k) const {
  Vec2 delta = to.getPosition() - from.getPosition();
  float dist = delta.length();
  float force = (dist * dist) / k;
  return delta.normalized() * force;
}

void ForceDirectedLayout::normalizeToCanvas(Graph& graph,
                                            const LayoutConfig& config) {
  auto& nodes = graph.getNodesMut();
  if (nodes.empty()) return;

  float minX = nodes[0].getPosition().x, maxX = minX;
  float minY = nodes[0].getPosition().y, maxY = minY;

  for (const auto& node : nodes) {
    Vec2 pos = node.getPosition();
    minX = std::min(minX, pos.x);
    maxX = std::max(maxX, pos.x);
    minY = std::min(minY, pos.y);
    maxY = std::max(maxY, pos.y);
  }

  float rangeX = std::max(maxX - minX, 1.0f);
  float rangeY = std::max(maxY - minY, 1.0f);
  float usableW = config.canvasWidth - 2.0f * config.padding;
  float usableH = config.canvasHeight - 2.0f * config.padding;

  float scaleX = usableW / rangeX;
  float scaleY = usableH / rangeY;

  float gcx = (minX + maxX) / 2.0f;
  float gcy = (minY + maxY) / 2.0f;
  float ccx = config.canvasWidth / 2.0f;
  float ccy = config.canvasHeight / 2.0f;

  for (auto& node : nodes) {
    Vec2 pos = node.getPosition();
    float nx = ccx + (pos.x - gcx) * scaleX;
    float ny = ccy + (pos.y - gcy) * scaleY;
    node.setPosition({nx, ny});
  }

  constexpr float nodeW = 150.0f;
  constexpr float nodeH = 48.0f;

  for (int pass = 0; pass < 80; ++pass) {
    bool anyOverlap = false;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
      for (std::size_t j = i + 1; j < nodes.size(); ++j) {
        Vec2 pi = nodes[i].getPosition();
        Vec2 pj = nodes[j].getPosition();
        float dx = std::abs(pi.x - pj.x);
        float dy = std::abs(pi.y - pj.y);
        float overlapX = nodeW - dx;
        float overlapY = nodeH - dy;

        if (overlapX > 0 && overlapY > 0) {
          anyOverlap = true;
          Vec2 delta = pi - pj;
          if (delta.length() < 0.1f) delta = {1.0f, 0.3f};
          Vec2 push =
              delta.normalized() * (std::min(overlapX, overlapY) * 0.55f);
          nodes[i].setPosition(pi + push);
          nodes[j].setPosition(pj + push * -1.0f);
        }
      }
    }
    if (!anyOverlap) break;
  }
}

void ForceDirectedLayout::apply(Graph& graph, const LayoutConfig& config) {
  auto& nodes = graph.getNodesMut();
  if (nodes.size() <= 1) {
    if (nodes.size() == 1)
      nodes[0].setPosition(
          {config.canvasWidth / 2.0f, config.canvasHeight / 2.0f});
    return;
  }

  initializePositions(graph, config);

  float area = config.canvasWidth * config.canvasHeight;
  float k = std::sqrt(area / static_cast<float>(nodes.size()));
  float temperature = config.initialTemperature;

  std::unordered_map<int, std::size_t> idToIdx;
  for (std::size_t i = 0; i < nodes.size(); ++i) idToIdx[nodes[i].getID()] = i;

  std::vector<Vec2> displacements(nodes.size());

  for (int iter = 0; iter < config.iterations; ++iter) {
    std::fill(displacements.begin(), displacements.end(), Vec2{0.0f, 0.0f});

    for (std::size_t i = 0; i < nodes.size(); ++i) {
      for (std::size_t j = i + 1; j < nodes.size(); ++j) {
        Vec2 rep = computeRepulsion(nodes[i], nodes[j], k);
        displacements[i] += rep;
        displacements[j] += rep * -1.0f;
      }
    }

    for (const auto& edge : graph.getEdges()) {
      auto fi = idToIdx.find(edge.getFromID());
      auto ti = idToIdx.find(edge.getToID());
      if (fi == idToIdx.end() || ti == idToIdx.end()) continue;

      Vec2 att = computeAttraction(nodes[fi->second], nodes[ti->second], k);
      displacements[fi->second] += att;
      displacements[ti->second] += att * -1.0f;
    }

    float cx = config.canvasWidth / 2.0f;
    float cy = config.canvasHeight / 2.0f;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
      Vec2 pos = nodes[i].getPosition();
      Vec2 toCenter = Vec2{cx, cy} - pos;
      displacements[i] += toCenter * 0.01f;
    }

    for (std::size_t i = 0; i < nodes.size(); ++i) {
      float len = displacements[i].length();
      if (len < 1e-6f) continue;
      float clampedLen = std::min(len, temperature);
      Vec2 newPos =
          nodes[i].getPosition() + displacements[i].normalized() * clampedLen;
      nodes[i].setPosition(newPos);
    }

    temperature *= config.coolingFactor;
    if (temperature < 0.01f) break;
  }

  normalizeToCanvas(graph, config);
}
}  // namespace autol
