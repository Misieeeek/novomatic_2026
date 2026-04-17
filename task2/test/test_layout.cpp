#include <gtest/gtest.h>

#include <cmath>
#include <set>

import AutoLayout.Vec2;
import AutoLayout.Edge;
import AutoLayout.Graph;
import AutoLayout.Node;
import AutoLayout.Layout;

using namespace autol;

class LayoutTest : public ::testing::Test {
 protected:
  Graph makeTriangle() {
    Graph g;
    g.addNode(Node(1, "A", {0, 0}));
    g.addNode(Node(2, "B", {0, 0}));
    g.addNode(Node(3, "C", {0, 0}));
    g.addEdge(Edge(1, 2));
    g.addEdge(Edge(2, 3));
    g.addEdge(Edge(3, 1));
    return g;
  }
  void SetUp() override { config_.iterations = 50; }

  LayoutConfig config_;
  ForceDirectedLayout layout_;
};

TEST_F(LayoutTest, NodesGetSeparated) {
  Graph graph = makeTriangle();
  layout_.apply(graph, config_);

  const auto& nodes = graph.getNodes();
  for (std::size_t i = 0; i < nodes.size(); ++i) {
    for (std::size_t j = i + 1; j < nodes.size(); ++j) {
      Vec2 diff = nodes[i].getPosition() - nodes[j].getPosition();
      float dist = diff.length();
      EXPECT_GT(dist, 10.0f) << "Nodes " << nodes[i].getID() << " and "
                             << nodes[j].getID() << " are too close: " << dist;
    }
  }
}

TEST_F(LayoutTest, NodesStayWithinCanvas) {
  Graph graph = makeTriangle();
  layout_.apply(graph, config_);

  for (const auto& node : graph.getNodes()) {
    Vec2 pos = node.getPosition();
    EXPECT_GE(pos.x, 0.0f);
    EXPECT_LE(pos.x, config_.canvasWidth);
    EXPECT_GE(pos.y, 0.0f);
    EXPECT_LE(pos.y, config_.canvasHeight);
  }
}

TEST_F(LayoutTest, SingleNodeCenteredOnCanvas) {
  Graph graph;
  graph.addNode(Node(1, "Solo", {0, 0}));
  layout_.apply(graph, config_);

  Vec2 pos = graph.getNodes()[0].getPosition();
  EXPECT_FLOAT_EQ(pos.x, config_.canvasWidth / 2.0f);
  EXPECT_FLOAT_EQ(pos.y, config_.canvasHeight / 2.0f);
}

TEST_F(LayoutTest, EmptyGraphDoesNotCrash) {
  Graph graph;
  EXPECT_NO_THROW(layout_.apply(graph, config_));
}

TEST_F(LayoutTest, LargerGraphProducesUniquePositions) {
  Graph graph;
  for (int i = 1; i <= 10; ++i) {
    graph.addNode(Node(i, "N" + std::to_string(i), {0, 0}));
  }
  for (int i = 1; i < 10; ++i) {
    graph.addEdge(Edge(i, i + 1));
  }

  layout_.apply(graph, config_);

  std::set<std::pair<int, int>> positions;
  for (const auto& node : graph.getNodes()) {
    Vec2 pos = node.getPosition();
    auto key = std::make_pair(static_cast<int>(pos.x), static_cast<int>(pos.y));
    positions.insert(key);
  }
  EXPECT_EQ(positions.size(), 10u);
}

TEST_F(LayoutTest, ConnectedNodesPullCloser) {
  Graph graph;
  graph.addNode(Node(1, "A", {0, 0}));
  graph.addNode(Node(2, "B", {0, 0}));
  graph.addNode(Node(3, "C", {0, 0}));
  graph.addEdge(Edge(1, 2));

  layout_.apply(graph, config_);

  auto a = graph.findNode(1)->get().getPosition();
  auto b = graph.findNode(2)->get().getPosition();
  auto c = graph.findNode(3)->get().getPosition();

  float distAB = (a - b).length();
  float distAC = (a - c).length();
  float distBC = (b - c).length();

  EXPECT_LT(distAB, std::max(distAC, distBC))
      << "Connected nodes A-B should be closer than unconnected pairs";
}
