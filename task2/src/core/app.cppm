module;

#include <filesystem>
#include <memory>

export module AutoLayout.App;

import AutoLayout.Layout;
import AutoLayout.Render;
import AutoLayout.Loader;

export namespace autol {

class App {
 public:
  App(std::unique_ptr<IGraphLoader> loader,
      std::unique_ptr<ILayoutStrategy> layout, std::unique_ptr<IRender> render);
  void run(const std::filesystem::path& inputPath,
           const std::filesystem::path& outputPath);

 private:
  void shutdown() {}

  std::unique_ptr<IRender> render_;
  std::unique_ptr<ILayoutStrategy> layout_;
  std::unique_ptr<IGraphLoader> loader_;
  LayoutConfig config_;
};

}  // namespace autol
