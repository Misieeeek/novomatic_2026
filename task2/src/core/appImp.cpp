module;

#include <filesystem>
#include <memory>

module AutoLayout.App;

import AutoLayout.Graph;
import AutoLayout.Layout;
import AutoLayout.Loader;

namespace autol {

App::App(std::unique_ptr<IGraphLoader> loader,
         std::unique_ptr<ILayoutStrategy> layout,
         std::unique_ptr<IRender> render)
    : loader_(std::move(loader)),
      layout_(std::move(layout)),
      render_(std::move(render)) {}

void App::run(const std::filesystem::path& inputPath,
              const std::filesystem::path& outputPath) {
  Graph graph = loader_->load(inputPath);

  layout_->apply(graph, config_);

  render_->setOutputPath(outputPath);
  render_->render(graph);
}
}  // namespace autol
