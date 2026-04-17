#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

import AutoLayout.Layout;
import AutoLayout.Graph;
import AutoLayout.Node;
import AutoLayout.Edge;
import AutoLayout.Vec2;
import AutoLayout.App;
import AutoLayout.Loader;
import AutoLayout.Exporter;

using namespace autol;

class JsonExporterTest : public ::testing::Test {
 protected:
  void SetUp() override {
    tmpDir_ = std::filesystem::temp_directory_path() / "autol_export_test";
    std::filesystem::create_directories(tmpDir_);
  }

  void TearDown() override { std::filesystem::remove_all(tmpDir_); }

  std::filesystem::path tmpDir_;
  JsonGraphExporter exporter_;
};

TEST_F(JsonExporterTest, SavesAndReloadsCorrectly) {
  Graph graph;
  graph.addNode(Node(1, "Alpha", {100.5f, 200.75f}));
  graph.addNode(Node(2, "Beta", {300.0f, 400.0f}));
  graph.addEdge(Edge(1, 2));

  auto path = tmpDir_ / "out.json";
  ASSERT_TRUE(exporter_.save(graph, path));
  ASSERT_TRUE(std::filesystem::exists(path));

  JsonGraphLoader loader;
  Graph reloaded = loader.load(path);

  EXPECT_EQ(reloaded.nodeCount(), 2);
  EXPECT_EQ(reloaded.edgeCount(), 1);

  auto n1 = reloaded.findNode(1);
  ASSERT_TRUE(n1.has_value());
  EXPECT_EQ(n1->get().getName(), "Alpha");
  EXPECT_NEAR(n1->get().getPosition().x, 100.5f, 0.1f);
  EXPECT_NEAR(n1->get().getPosition().y, 200.75f, 0.1f);

  auto n2 = reloaded.findNode(2);
  ASSERT_TRUE(n2.has_value());
  EXPECT_EQ(n2->get().getName(), "Beta");
}

TEST_F(JsonExporterTest, PreservesEdgeDirections) {
  Graph graph;
  graph.addNode(Node(10, "X", {0, 0}));
  graph.addNode(Node(20, "Y", {1, 1}));
  graph.addEdge(Edge(10, 20));
  graph.addEdge(Edge(20, 10));

  auto path = tmpDir_ / "edges.json";
  ASSERT_TRUE(exporter_.save(graph, path));

  JsonGraphLoader loader;
  Graph reloaded = loader.load(path);
  EXPECT_EQ(reloaded.edgeCount(), 2);

  const auto& edges = reloaded.getEdges();
  EXPECT_EQ(edges[0].getFromID(), 10);
  EXPECT_EQ(edges[0].getToID(), 20);
  EXPECT_EQ(edges[1].getFromID(), 20);
  EXPECT_EQ(edges[1].getToID(), 10);
}

TEST_F(JsonExporterTest, FailsOnInvalidPath) {
  Graph graph;
  graph.addNode(Node(1, "A", {0, 0}));
  EXPECT_FALSE(exporter_.save(graph, "/nonexistent/dir/file.json"));
}

TEST_F(JsonExporterTest, HandlesEmptyGraph) {
  Graph graph;
  auto path = tmpDir_ / "empty.json";
  ASSERT_TRUE(exporter_.save(graph, path));

  JsonGraphLoader loader;
  Graph reloaded = loader.load(path);
  EXPECT_EQ(reloaded.nodeCount(), 0);
  EXPECT_EQ(reloaded.edgeCount(), 0);
}
