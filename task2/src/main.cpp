#include <filesystem>
#include <iostream>
#include <memory>

import AutoLayout.App;
import AutoLayout.Render;
import AutoLayout.Layout;
import AutoLayout.Loader;

int main(int argc, char* argv[]) {
  std::filesystem::path inputPath = "data/sample.json";
  std::filesystem::path outputPath = "output.png";

  if (argc >= 2) {
    inputPath = argv[1];
  }
  if (argc >= 3) {
    outputPath = argv[2];
  }

  try {
    autol::App app(std::make_unique<autol::JsonGraphLoader>(),
                   std::make_unique<autol::ForceDirectedLayout>(),
                   std::make_unique<autol::SFMLRender>(1920, 1080));
    app.run(inputPath, outputPath);
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
}
