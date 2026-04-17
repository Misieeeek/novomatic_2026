module;

#include <optional>
#include <string_view>

export module Logger.LogParser;

import Logger.LogEntry;

export namespace logg {

class ILogParser {
 public:
  virtual ~ILogParser() = default;
  [[nodiscard]] virtual std::optional<LogEntry> parse(
      std::string_view line) const = 0;
};

class LogParser final : public ILogParser {
 public:
  [[nodiscard]] std::optional<LogEntry> parse(
      std::string_view line) const override;

  [[nodiscard]] static std::optional<LogEntry::TimePoint> parseTimestamp(
      std::string_view text) noexcept;
};
}  // namespace logg
