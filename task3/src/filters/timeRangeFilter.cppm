module;

#include <optional>

export module Logger.TimeRangeFilter;

import Logger.ILogFilter;
import Logger.LogEntry;

export namespace logg {

class TimeRangeFilter final : public ILogFilter {
 public:
  TimeRangeFilter(std::optional<LogEntry::TimePoint> from,
                  std::optional<LogEntry::TimePoint> to);

  [[nodiscard]] bool matches(const LogEntry& entry) const override;

 private:
  std::optional<LogEntry::TimePoint> from_;
  std::optional<LogEntry::TimePoint> to_;
};
}  // namespace logg
