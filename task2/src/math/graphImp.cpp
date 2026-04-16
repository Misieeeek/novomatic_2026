module;

#include <algorithm>
#include <functional>
#include <optional>
#include <ranges>
#include <utility>
#include <vector>

module AutoLayout.Graph;

import AutoLayout.Node;

namespace autol {

void Graph::addNode(Node node) { nodes_.push_back(std::move(node)); }

void Graph::addEdge(Edge edge) { edges_.push_back(std::move(edge)); }

const std::vector<Node>& Graph::getNodes() const { return nodes_; }

const std::vector<Edge>& Graph::getEdges() const { return edges_; }

std::vector<Node>& Graph::getNodesMut() { return nodes_; }

std::optional<std::reference_wrapper<Node>> Graph::findNode(int id) {
  auto it = std::ranges::find_if(
      nodes_, [id](const Node& n) { return n.getID() == id; });
  if (it != nodes_.end()) return std::ref(*it);
  return std::nullopt;
}

std::optional<std::reference_wrapper<const Node>> Graph::findNode(
    int id) const {
  auto it = std::ranges::find_if(
      nodes_, [id](const Node& n) { return n.getID() == id; });
  if (it != nodes_.end()) return std::cref(*it);
  return std::nullopt;
}

std::size_t Graph::nodeCount() const { return nodes_.size(); }

std::size_t Graph::edgeCount() const { return edges_.size(); }

}  // namespace autol
