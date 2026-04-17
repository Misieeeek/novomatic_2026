module;

#include <chrono>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

module Logger.TimeRangeFilter;

import Logger.LogEntry;

namespace logg {

TimeRangeFilter::TimeRangeFilter(std::optional<LogEntry::TimePoint> from,
                                 std::optional<LogEntry::TimePoint> to)
    : from_{std::move(from)}, to_{std::move(to)} {}

bool TimeRangeFilter::matches(const LogEntry& entry) const {
  const auto& ts = entry.timestamp();
  if (from_.has_value() && ts < *from_) return false;
  if (to_.has_value() && ts > *to_) return false;
  return true;
}
}  // namespace logg
