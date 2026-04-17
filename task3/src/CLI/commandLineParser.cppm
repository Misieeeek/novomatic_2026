module;

#include <span>
#include <string>
#include <string_view>

export module Logger.cmdParser;

import Logger.FilterCriteria;

export namespace logg {
class CommandLineParser {
 public:
  [[nodiscard]] FilterCriteria parse(
      std::span<const std::string_view> args) const;
  [[nodiscard]] static std::string helpText();
};
}  // namespace logg
