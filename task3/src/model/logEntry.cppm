module;

#include <chrono>
#include <string>

export module Logger.LogEntry;

import Logger.LogLevel;

export namespace logg {

class LogEntry {
 public:
  using TimePoint = std::chrono::system_clock::time_point;

  LogEntry() = default;
  LogEntry(TimePoint timestamp, LogLevel level, std::string source,
           std::string message);

  [[nodiscard]] const TimePoint& timestamp() const noexcept {
    return timestamp_;
  }
  [[nodiscard]] LogLevel level() const noexcept { return level_; }
  [[nodiscard]] const std::string& source() const noexcept { return source_; }
  [[nodiscard]] const std::string& message() const noexcept { return message_; }

  [[nodiscard]] std::string toString() const;

  bool operator==(const LogEntry& other) const noexcept;

 private:
  TimePoint timestamp_{};
  LogLevel level_{LogLevel::UNKNOWN};
  std::string source_{};
  std::string message_{};
};
}  // namespace logg
