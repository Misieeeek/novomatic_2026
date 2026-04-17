module;

#include <filesystem>
#include <iostream>
#include <memory>

module AutoLayout.App;

import AutoLayout.Exporter;
import AutoLayout.Graph;
import AutoLayout.Layout;
import AutoLayout.Loader;

namespace autol {

App::App(std::unique_ptr<IGraphLoader> loader,
         std::unique_ptr<IGraphExporter> exporter,
         std::unique_ptr<ILayoutStrategy> layout,
         std::unique_ptr<IRender> render, LayoutConfig config)
    : loader_(std::move(loader)),
      exporter_(std::move(exporter)),
      layout_(std::move(layout)),
      render_(std::move(render)),
      config_(config) {}

Graph App::loadAndLayout(const std::filesystem::path& inputPath) {
  Graph graph = loader_->load(inputPath);

  layout_->apply(graph, config_);
  return graph;
}

void App::saveOutcome(const Graph& graph,
                      const std::filesystem::path& inputPath) {
  auto outcomePath =
      inputPath.parent_path() /
      (inputPath.stem().string() + "Outcome" + inputPath.extension().string());

  if (exporter_->save(graph, outcomePath)) {
    std::cout << "      Saved successfully.\n";
  } else {
    std::cerr << "      Warning: failed to save " << outcomePath << "\n";
  }
}

void App::run(const std::filesystem::path& inputPath) {
  Graph graph = loadAndLayout(inputPath);
  saveOutcome(graph, inputPath);
  render_->display(graph);
}

void App::runExport(const std::filesystem::path& inputPath,
                    const std::filesystem::path& outputPath) {
  Graph graph = loadAndLayout(inputPath);
  saveOutcome(graph, inputPath);
  render_->setOutputPath(outputPath);
  render_->render(graph);
}
}  // namespace autol
