module;

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/PrimitiveType.hpp>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

module AutoLayout.Render;

import AutoLayout.NodeDraw;
import AutoLayout.Node;
import AutoLayout.EdgeDraw;
import AutoLayout.Graph;

namespace autol {
SFMLRender::SFMLRender(unsigned int width, unsigned int height)
    : width_(width), height_(height) {
  if (!font_.openFromFile(cFontPath_)) {
    throw std::runtime_error(std::string("Failed to load font from: ") +
                             std::string(cFontPath_));
  }
}

void SFMLRender::drawBackground(sf::RenderTexture& texture) const {
  sf::RectangleShape bg(
      sf::Vector2f(static_cast<float>(width_), static_cast<float>(height_)));
  bg.setFillColor(sf::Color(25, 25, 35));
  texture.draw(bg);

  sf::Color gridColor(40, 40, 55);
  float step = 50.0f;
  for (float x = step; x < static_cast<float>(width_); x += step) {
    sf::Vertex line[] = {
        sf::Vertex(sf::Vector2f(x, 0), gridColor),
        sf::Vertex(sf::Vector2f(x, static_cast<float>(height_)), gridColor)};
    texture.draw(line, 2, sf::PrimitiveType::Lines);
  }
  for (float y = step; y < static_cast<float>(height_); y += step) {
    sf::Vertex line[] = {
        sf::Vertex(sf::Vector2f(0, y), gridColor),
        sf::Vertex(sf::Vector2f(static_cast<float>(width_), y), gridColor)};
    texture.draw(line, 2, sf::PrimitiveType::Lines);
  }
}

void SFMLRender::drawNodes(sf::RenderTexture& texture, const Graph& graph,
                           NodeInfoList& nodeInfo) const {
  for (const auto& node : graph.getNodes()) {
    NodeDrawable drawable(node, font_);
    texture.draw(drawable);
    nodeInfo.push_back(NodeInfo{.center = drawable.getCenter(),
                                .bounds = drawable.getBounds()});
  }
}

void SFMLRender::drawEdges(sf::RenderTexture& texture, const Graph& graph,
                           const NodeInfoList& nodeInfo) const {
  std::unordered_map<int, std::size_t> IDToIndex;
  const auto& nodes = graph.getNodes();
  for (std::size_t i = 0; i < nodes.size(); ++i) {
    IDToIndex[nodes[i].getID()] = i;
  }

  for (const auto& edge : graph.getEdges()) {
    auto fromIt = IDToIndex.find(edge.getFromID());
    auto toIt = IDToIndex.find(edge.getToID());
    if (fromIt == IDToIndex.end() || toIt == IDToIndex.end()) {
      continue;
    }

    const auto& from = nodeInfo[fromIt->second];
    const auto& to = nodeInfo[toIt->second];

    EdgeDrawable drawable(from.center, to.center, from.bounds, to.bounds);
    texture.draw(drawable);
  }
}

void SFMLRender::drawTitle(sf::RenderTexture& texture) const {
  sf::Text title(font_);
  title.setFont(font_);
  title.setString("Visual Graph Engine");
  title.setCharacterSize(22);
  title.setFillColor(sf::Color(120, 140, 180));
  title.setPosition({20.0f, 12.0f});
  texture.draw(title);
}

void SFMLRender::render(const Graph& graph) {
  sf::RenderTexture texture;
  if (!texture.resize(sf::Vector2u(width_, height_))) {
    throw std::runtime_error("Failed to create render texture");
  }

  texture.clear(sf::Color::Transparent);
  drawBackground(texture);

  NodeInfoList nodeInfo;
  nodeInfo.reserve(graph.nodeCount());

  drawNodes(texture, graph, nodeInfo);
  drawEdges(texture, graph, nodeInfo);
  drawTitle(texture);

  texture.display();

  sf::Image image = texture.getTexture().copyToImage();
  if (!image.saveToFile(outputPath_.string())) {
    throw std::runtime_error("Failed to save image to: " +
                             outputPath_.string());
  }
}

void SFMLRender::setOutputPath(const std::filesystem::path& output) {
  outputPath_ = output;
}

}  // namespace autol
