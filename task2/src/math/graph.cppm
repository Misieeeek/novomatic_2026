module;

#include <memory>
#include <optional>
#include <vector>

export module AutoLayout.Graph;

import AutoLayout.Node;
import AutoLayout.Edge;

export namespace autol {
class Graph {
 public:
  void addNode(Node node);
  void addEdge(Edge edge);

  [[nodiscard]] const std::vector<Node>& getNodes() const;
  [[nodiscard]] const std::vector<Edge>& getEdges() const;
  [[nodiscard]] std::vector<Node>& getNodesMut();

  [[nodiscard]] std::optional<std::reference_wrapper<Node>> findNode(int id);
  [[nodiscard]] std::optional<std::reference_wrapper<const Node>> findNode(
      int id) const;

  [[nodiscard]] std::size_t nodeCount() const;
  [[nodiscard]] std::size_t edgeCount() const;

 private:
  std::vector<Node> nodes_;
  std::vector<Edge> edges_;
};

}  // namespace autol
