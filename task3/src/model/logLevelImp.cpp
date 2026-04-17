module;

#include <algorithm>
#include <cctype>
#include <string>
#include <string_view>

module Logger.LogLevel;

namespace logg {
namespace {

std::string toUpper(std::string_view s) {
  std::string r;
  r.reserve(s.size());
  for (char c : s) {
    r.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
  }
  return r;
}
}  // namespace

LogLevel LogLevelUtils::fromString(std::string_view text) noexcept {
  auto upper = toUpper(text);
  if (upper == "TRACE") return LogLevel::TRACE;
  if (upper == "DEBUG") return LogLevel::DEBUG;
  if (upper == "INFO") return LogLevel::INFO;
  if (upper == "WARN" || upper == "WARNING") return LogLevel::WARN;
  if (upper == "ERROR" || upper == "ERR") return LogLevel::ERROR;
  if (upper == "FATAL" || upper == "CRITICAL") return LogLevel::FATAL;
  return LogLevel::UNKNOWN;
}

std::string LogLevelUtils::toString(LogLevel level) {
  switch (level) {
    case LogLevel::TRACE:
      return "TRACE";
    case LogLevel::DEBUG:
      return "DEBUG";
    case LogLevel::INFO:
      return "INFO";
    case LogLevel::WARN:
      return "WARN";
    case LogLevel::ERROR:
      return "ERROR";
    case LogLevel::FATAL:
      return "FATAL";
    case LogLevel::UNKNOWN:
    default:
      return "UNKNOWN";
  }
}
}  // namespace logg
