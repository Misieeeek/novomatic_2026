module;

#include <string>
#include <string_view>

export module Logger.LogLevel;

export namespace logg {
enum class LogLevel { TRACE, DEBUG, INFO, WARN, ERROR, FATAL, UNKNOWN };

class LogLevelUtils {
 public:
  [[nodiscard]] static LogLevel fromString(std::string_view text) noexcept;
  [[nodiscard]] static std::string toString(LogLevel level);
};
}  // namespace logg
