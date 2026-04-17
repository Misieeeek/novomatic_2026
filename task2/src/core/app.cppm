module;

#include <filesystem>
#include <memory>

export module AutoLayout.App;

import AutoLayout.Exporter;

import AutoLayout.Graph;
import AutoLayout.Layout;
import AutoLayout.Render;
import AutoLayout.Loader;

export namespace autol {

class App {
 public:
  App(std::unique_ptr<IGraphLoader> loader,
      std::unique_ptr<IGraphExporter> exporter,
      std::unique_ptr<ILayoutStrategy> layout, std::unique_ptr<IRender> render,
      LayoutConfig config = {});
  void run(const std::filesystem::path& inputPath);
  void runExport(const std::filesystem::path& inputPath,
                 const std::filesystem::path& outputPath);

 private:
  Graph loadAndLayout(const std::filesystem::path& inputPath);
  void saveOutcome(const Graph& graph, const std::filesystem::path& inputPath);

  std::unique_ptr<IRender> render_;
  std::unique_ptr<ILayoutStrategy> layout_;
  std::unique_ptr<IGraphLoader> loader_;
  std::unique_ptr<IGraphExporter> exporter_;
  LayoutConfig config_;
};

}  // namespace autol
