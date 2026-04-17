module;

#include <span>
#include <vector>

export module Logger.LogAnalyzer;

import Logger.ILogFilter;
import Logger.LogEntry;

export namespace logg {
class LogAnalyzer {
 public:
  [[nodiscard]] std::vector<LogEntry> filter(std::span<const LogEntry> entries,
                                             const ILogFilter& filter) const;

  [[nodiscard]] std::size_t count(std::span<const LogEntry> entries,
                                  const ILogFilter& filter) const;
};
}  // namespace logg
