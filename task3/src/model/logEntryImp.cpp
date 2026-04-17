module;

#include <chrono>
#include <format>
#include <iomanip>
#include <sstream>
#include <string>

module Logger.LogEntry;

import Logger.LogLevel;

namespace logg {

LogEntry::LogEntry(TimePoint timestamp, LogLevel level, std::string source,
                   std::string message)
    : timestamp_{timestamp},
      level_{level},
      source_{std::move(source)},
      message_{std::move(message)} {}

std::string LogEntry::toString() const {
  auto local_time = std::chrono::current_zone()->to_local(timestamp_);

  return std::format("[{:%Y-%m-%dT%H:%M:%S}] [{}] [{}] {}", local_time,
                     LogLevelUtils::toString(level_), source_, message_);
}

bool LogEntry::operator==(const LogEntry& other) const noexcept {
  return timestamp_ == other.timestamp_ && level_ == other.level_ &&
         source_ == other.source_ && message_ == other.message_;
}
}  // namespace logg
