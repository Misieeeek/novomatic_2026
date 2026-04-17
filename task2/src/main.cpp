#include <filesystem>
#include <iostream>
#include <memory>

import AutoLayout.App;
import AutoLayout.Render;
import AutoLayout.Layout;
import AutoLayout.Loader;
import AutoLayout.Exporter;

int main(int argc, char* argv[]) {
  std::filesystem::path inputPath = "data/sample.json";
  std::filesystem::path outputPath;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if ((arg == "-o" || arg == "--output") && i + 1 < argc) {
      outputPath = argv[++i];
    } else if (arg == "-h" || arg == "--help") {
      std::cout << "Usage: visual_graph [input.json] [-o output.png]\n"
                << "  No -o flag: opens interactive window\n"
                << "  With -o:    exports to PNG file\n\n"
                << "  Layout is always saved to <input>Outcome.json\n\n"
                << "Interactive controls:\n"
                << "  Scroll     Zoom in/out\n"
                << "  Drag       Pan the view\n"
                << "  R          Reset view\n"
                << "  S          Save screenshot\n"
                << "  Esc        Quit\n";
      return 0;
    } else {
      inputPath = arg;
    }
  }

  try {
    autol::App app(std::make_unique<autol::JsonGraphLoader>(),
                   std::make_unique<autol::JsonGraphExporter>(),
                   std::make_unique<autol::ForceDirectedLayout>(),
                   std::make_unique<autol::SFMLRender>(1920, 1080));

    if (outputPath.empty()) {
      app.run(inputPath);
    } else {
      app.runExport(inputPath, outputPath);
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
}
