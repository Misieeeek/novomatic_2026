module;

#include <fstream>
#include <nlohmann/json.hpp>

module AutoLayout.Loader;

import AutoLayout.Graph;
import AutoLayout.Edge;
import AutoLayout.Node;

namespace autol {

Graph JsonGraphLoader::load(const std::filesystem::path& path) const {
  std::ifstream file(path);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open file: " + path.string());
  }

  nlohmann::json data;
  try {
    data = nlohmann::json::parse(file);
  } catch (const nlohmann::json::parse_error& e) {
    throw std::runtime_error(std::string("JSON parse error: ") + e.what());
  }

  Graph graph;

  if (!data.contains("nodes") || !data["nodes"].is_array()) {
    throw std::runtime_error("JSON must contain a 'nodes' array");
  }

  for (const auto& jnode : data["nodes"]) {
    int id = jnode.at("id").get<int>();
    std::string name = jnode.at("name").get<std::string>();
    float x = jnode.value("x", 0.0f);
    float y = jnode.value("y", 0.0f);
    graph.addNode(Node(id, std::move(name), {x, y}));
  }

  if (data.contains("edges") && data["edges"].is_array()) {
    for (const auto& jedge : data["edges"]) {
      int from = jedge.at("from").get<int>();
      int to = jedge.at("to").get<int>();
      graph.addEdge(Edge(from, to));
    }
  }

  return graph;
}
}  // namespace autol
