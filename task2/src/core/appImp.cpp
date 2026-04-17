module;

#include <filesystem>
#include <memory>

module AutoLayout.App;

import AutoLayout.Graph;
import AutoLayout.Layout;

namespace autol {

App::App(std::unique_ptr<ILayoutStrategy> layout,
         std::unique_ptr<IRender> render)
    : layout_(std::move(layout)), render_(std::move(render)) {}

void App::run(const std::filesystem::path& inputPath,
              const std::filesystem::path& outputPath) {}
}  // namespace autol
