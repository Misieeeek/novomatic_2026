module;

#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>

module AutoLayout.Exporter;

import AutoLayout.Graph;

namespace autol {

bool JsonGraphExporter::save(const Graph& graph,
                             const std::filesystem::path& path) const {
  nlohmann::json data;

  auto& jnodes = data["nodes"];
  jnodes = nlohmann::json::array();
  for (const auto& node : graph.getNodes()) {
    jnodes.push_back(
        {{"id", node.getID()},
         {"name", node.getName()},
         {"x", std::round(node.getPosition().x * 100.0f) / 100.0f},
         {"y", std::round(node.getPosition().y * 100.0f) / 100.0f}});
  }

  auto& jedges = data["edges"];
  jedges = nlohmann::json::array();
  for (const auto& edge : graph.getEdges()) {
    jedges.push_back({{"from", edge.getFromID()}, {"to", edge.getToID()}});
  }

  std::ofstream file(path);
  if (!file.is_open()) return false;

  file << data.dump(4);
  return file.good();
}
}  // namespace autol
