#include <gtest/gtest.h>

#include <cmath>
#include <fstream>
#include <nlohmann/json.hpp>
#include <set>

import AutoLayout.Layout;
import AutoLayout.Graph;
import AutoLayout.Node;
import AutoLayout.Edge;
import AutoLayout.Vec2;
import AutoLayout.App;
import AutoLayout.Loader;

using namespace autol;
class JsonLoaderTest : public ::testing::Test {
 protected:
  void SetUp() override {
    tmpDir_ = std::filesystem::temp_directory_path() / "autol_test";
    std::filesystem::create_directories(tmpDir_);
  }

  void TearDown() override { std::filesystem::remove_all(tmpDir_); }

  std::filesystem::path writeJson(const std::string& filename,
                                  const std::string& content) {
    auto path = tmpDir_ / filename;
    std::ofstream f(path);
    f << content;
    return path;
  }

  std::filesystem::path tmpDir_;
  JsonGraphLoader loader_;
};

TEST_F(JsonLoaderTest, LoadsValidGraph) {
  auto path = writeJson("valid.json", R"({
        "nodes": [
            {"id": 1, "name": "Alpha", "x": 10, "y": 20},
            {"id": 2, "name": "Beta", "x": 30, "y": 40}
        ],
        "edges": [
            {"from": 1, "to": 2}
        ]
    })");

  Graph graph = loader_.load(path);
  EXPECT_EQ(graph.nodeCount(), 2);
  EXPECT_EQ(graph.edgeCount(), 1);
  EXPECT_EQ(graph.getNodes()[0].getName(), "Alpha");
  EXPECT_FLOAT_EQ(graph.getNodes()[0].getPosition().x, 10.0f);
}

TEST_F(JsonLoaderTest, DefaultPositionIsZero) {
  auto path = writeJson("nopos.json", R"({
        "nodes": [{"id": 1, "name": "A"}],
        "edges": []
    })");

  Graph graph = loader_.load(path);
  EXPECT_FLOAT_EQ(graph.getNodes()[0].getPosition().x, 0.0f);
  EXPECT_FLOAT_EQ(graph.getNodes()[0].getPosition().y, 0.0f);
}

TEST_F(JsonLoaderTest, ThrowsOnMissingFile) {
  EXPECT_THROW(static_cast<void>(loader_.load("/nonexistent/path.json")),
               std::runtime_error);
}

TEST_F(JsonLoaderTest, ThrowsOnInvalidJson) {
  auto path = writeJson("bad.json", "not a json");
  EXPECT_THROW(static_cast<void>(loader_.load(path)), std::runtime_error);
}

TEST_F(JsonLoaderTest, ThrowsOnMissingNodesArray) {
  auto path = writeJson("nonodes.json", R"({"edges": []})");
  EXPECT_THROW(static_cast<void>(loader_.load(path)), std::runtime_error);
}

TEST_F(JsonLoaderTest, HandlesGraphWithNoEdges) {
  auto path = writeJson("noedges.json", R"({
        "nodes": [{"id": 1, "name": "Solo"}]
    })");

  Graph graph = loader_.load(path);
  EXPECT_EQ(graph.nodeCount(), 1);
  EXPECT_EQ(graph.edgeCount(), 0);
}

TEST_F(JsonLoaderTest, LoadsMultipleEdges) {
  auto path = writeJson("multi.json", R"({
        "nodes": [
            {"id": 1, "name": "A"},
            {"id": 2, "name": "B"},
            {"id": 3, "name": "C"}
        ],
        "edges": [
            {"from": 1, "to": 2},
            {"from": 2, "to": 3},
            {"from": 1, "to": 3}
        ]
    })");

  Graph graph = loader_.load(path);
  EXPECT_EQ(graph.edgeCount(), 3);
}
