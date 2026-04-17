module;

#include <filesystem>
#include <memory>

export module AutoLayout.App;

import AutoLayout.Render;

export namespace autol {

class App {
 public:
  App(std::unique_ptr<IRender> render);
  void run(const std::filesystem::path& inputPath,
           const std::filesystem::path& outputPath);

 private:
  void shutdown() {}

  std::unique_ptr<IRender> render_;
};

}  // namespace autol
