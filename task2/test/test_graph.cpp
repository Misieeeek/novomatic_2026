#include <gtest/gtest.h>

import AutoLayout.Node;
import AutoLayout.Graph;
import AutoLayout.Edge;
import AutoLayout.Vec2;

using namespace autol;

TEST(NodeTest, StoresIDNamePosition) {
  Node node(1, "Start", {10.0f, 20.0f});
  EXPECT_EQ(node.getID(), 1);
  EXPECT_EQ(node.getName(), "Start");
  EXPECT_FLOAT_EQ(node.getPosition().x, 10.0f);
  EXPECT_FLOAT_EQ(node.getPosition().y, 20.0f);
}

TEST(NodeTest, PositionCanBeUpdated) {
  Node node(1, "A", {0, 0});
  node.setPosition({5.0f, 7.0f});
  EXPECT_FLOAT_EQ(node.getPosition().x, 5.0f);
  EXPECT_FLOAT_EQ(node.getPosition().y, 7.0f);
}

TEST(EdgeTest, StoresFromTo) {
  Edge edge(1, 2);
  EXPECT_EQ(edge.getFromID(), 1);
  EXPECT_EQ(edge.getToID(), 2);
}

TEST(GraphTest, AddAndRetrieveNodes) {
  Graph graph;
  graph.addNode(Node(1, "A", {0, 0}));
  graph.addNode(Node(2, "B", {0, 0}));
  EXPECT_EQ(graph.nodeCount(), 2);
  EXPECT_EQ(graph.getNodes()[0].getName(), "A");
  EXPECT_EQ(graph.getNodes()[1].getName(), "B");
}

TEST(GraphTest, AddAndRetrieveEdges) {
  Graph graph;
  graph.addEdge(Edge(1, 2));
  graph.addEdge(Edge(2, 3));
  EXPECT_EQ(graph.edgeCount(), 2);
}

TEST(GraphTest, FindNodeByID) {
  Graph graph;
  graph.addNode(Node(10, "X", {1, 2}));
  graph.addNode(Node(20, "Y", {3, 4}));

  auto found = graph.findNode(20);
  ASSERT_TRUE(found.has_value());
  EXPECT_EQ(found->get().getName(), "Y");

  auto notFound = graph.findNode(999);
  EXPECT_FALSE(notFound.has_value());
}

TEST(GraphTest, FindNodeByIDConst) {
  Graph graph;
  graph.addNode(Node(5, "Z", {0, 0}));
  const Graph& cref = graph;

  auto found = cref.findNode(5);
  ASSERT_TRUE(found.has_value());
  EXPECT_EQ(found->get().getName(), "Z");
}

TEST(Vec2Test, Arithmetic) {
  Vec2 a{3.0f, 4.0f};
  Vec2 b{1.0f, 2.0f};

  Vec2 sum = a + b;
  EXPECT_FLOAT_EQ(sum.x, 4.0f);
  EXPECT_FLOAT_EQ(sum.y, 6.0f);

  Vec2 diff = a - b;
  EXPECT_FLOAT_EQ(diff.x, 2.0f);
  EXPECT_FLOAT_EQ(diff.y, 2.0f);

  Vec2 scaled = a * 2.0f;
  EXPECT_FLOAT_EQ(scaled.x, 6.0f);
  EXPECT_FLOAT_EQ(scaled.y, 8.0f);
}

TEST(Vec2Test, Length) {
  Vec2 v{3.0f, 4.0f};
  EXPECT_FLOAT_EQ(v.length(), 5.0f);
}

TEST(Vec2Test, Normalized) {
  Vec2 v{0.0f, 5.0f};
  Vec2 n = v.normalized();
  EXPECT_FLOAT_EQ(n.x, 0.0f);
  EXPECT_FLOAT_EQ(n.y, 1.0f);
}

TEST(Vec2Test, NormalizedZeroVector) {
  Vec2 v{0.0f, 0.0f};
  Vec2 n = v.normalized();
  EXPECT_FLOAT_EQ(n.x, 0.0f);
  EXPECT_FLOAT_EQ(n.y, 0.0f);
}
