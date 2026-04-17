module;

#include <algorithm>
#include <charconv>
#include <chrono>
#include <ctime>
#include <optional>
#include <string_view>

module Logger.LogParser;

import Logger.LogEntry;
import Logger.LogLevel;

namespace logg {

namespace {
std::string_view ltrim(std::string_view s) {
  auto it = std::find_if(s.begin(), s.end(),
                         [](unsigned char c) { return !std::isspace(c); });
  return s.substr(static_cast<std::size_t>(it - s.begin()));
}

std::string_view rtrim(std::string_view s) {
  auto it = std::find_if(s.rbegin(), s.rend(),
                         [](unsigned char c) { return !std::isspace(c); });
  return s.substr(0, s.size() - static_cast<std::size_t>(it - s.rbegin()));
}

std::string_view trim(std::string_view s) { return rtrim(ltrim(s)); }

bool parseInt(std::string_view s, int& out) noexcept {
  auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), out);
  return ec == std::errc{} && ptr == s.data() + s.size();
}
}  // namespace

std::optional<LogEntry::TimePoint> LogParser::parseTimestamp(
    std::string_view text) noexcept {
  int year = 0, mon = 0, day = 0, hour = 0, min = 0, sec = 0;
  if (text.size() < 10) return std::nullopt;
  if (!parseInt(text.substr(0, 4), year)) return std::nullopt;
  if (text[4] != '-') return std::nullopt;
  if (!parseInt(text.substr(5, 2), mon)) return std::nullopt;
  if (text[7] != '-') return std::nullopt;
  if (!parseInt(text.substr(8, 2), day)) return std::nullopt;

  if (text.size() >= 19) {
    if (text[10] != 'T' && text[10] != ' ') return std::nullopt;
    if (!parseInt(text.substr(11, 2), hour)) return std::nullopt;
    if (text[13] != ':') return std::nullopt;
    if (!parseInt(text.substr(14, 2), min)) return std::nullopt;
    if (text[16] != ':') return std::nullopt;
    if (!parseInt(text.substr(17, 2), sec)) return std::nullopt;
  } else if (text.size() != 10) {
    return std::nullopt;
  }

  if (mon < 1 || mon > 12 || day < 1 || day > 31 || hour < 0 || hour > 23 ||
      min < 0 || min > 59 || sec < 0 || sec > 60) {
    return std::nullopt;
  }

  std::tm tm{};
  tm.tm_year = year - 1900;
  tm.tm_mon = mon - 1;
  tm.tm_mday = day;
  tm.tm_hour = hour;
  tm.tm_min = min;
  tm.tm_sec = sec;
  tm.tm_isdst = -1;
  auto t = std::mktime(&tm);
  if (t == -1) return std::nullopt;
  return std::chrono::system_clock::from_time_t(t);
}

std::optional<LogEntry> LogParser::parse(std::string_view line) const {
  auto trimmed = trim(line);
  if (trimmed.empty()) return std::nullopt;

  if (trimmed.front() != '[') return std::nullopt;
  auto tsEnd = trimmed.find(']');
  if (tsEnd == std::string_view::npos) return std::nullopt;
  auto tsText = trimmed.substr(1, tsEnd - 1);
  auto ts = parseTimestamp(tsText);
  if (!ts.has_value()) return std::nullopt;

  auto rest = ltrim(trimmed.substr(tsEnd + 1));
  if (rest.empty() || rest.front() != '[') return std::nullopt;
  auto lvEnd = rest.find(']');
  if (lvEnd == std::string_view::npos) return std::nullopt;
  auto lvText = rest.substr(1, lvEnd - 1);
  auto level = LogLevelUtils::fromString(lvText);

  rest = ltrim(rest.substr(lvEnd + 1));
  if (rest.empty() || rest.front() != '[') return std::nullopt;
  auto srcEnd = rest.find(']');
  if (srcEnd == std::string_view::npos) return std::nullopt;
  auto srcText = rest.substr(1, srcEnd - 1);

  auto msgView = rest.substr(srcEnd + 1);
  if (!msgView.empty() && msgView.front() == ' ') {
    msgView.remove_prefix(1);
  } else if (msgView.empty()) {
  } else {
    return std::nullopt;
  }
  msgView = rtrim(msgView);

  return LogEntry{*ts, level, std::string{srcText}, std::string{msgView}};
}
}  // namespace logg
