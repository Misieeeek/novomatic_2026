module;

#include <filesystem>

module AutoLayout.App;

import AutoLayout.Graph;

namespace autol {

App::App(std::unique_ptr<IRender> render) : render_(std::move(render)) {}

void App::run(const std::filesystem::path& inputPath,
              const std::filesystem::path& outputPath) {}
}  // namespace autol
