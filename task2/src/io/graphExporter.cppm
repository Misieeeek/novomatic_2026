module;

#include <filesystem>

export module AutoLayout.Exporter;

import AutoLayout.Graph;

export namespace autol {

class IGraphExporter {
 public:
  virtual ~IGraphExporter() = default;
  [[nodiscard]] virtual bool save(const Graph& graph,
                                  const std::filesystem::path& path) const = 0;
};

class JsonGraphExporter final : public IGraphExporter {
 public:
  [[nodiscard]] bool save(const Graph& graph,
                          const std::filesystem::path& path) const override;
};
}  // namespace autol
