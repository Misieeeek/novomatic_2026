module;

#include <span>
#include <string_view>

export module Logger.App;

export namespace logg {
class App {
 public:
  [[nodiscard]] int run(std::span<const std::string_view> args);

  [[nodiscard]] static int run(int argc, char** argv);
};
}  // namespace logg
