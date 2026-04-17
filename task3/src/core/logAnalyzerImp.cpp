module;

#include <span>
#include <vector>

module Logger.LogAnalyzer;

import Logger.ILogFilter;
import Logger.LogEntry;

namespace logg {

std::vector<LogEntry> LogAnalyzer::filter(std::span<const LogEntry> entries,
                                          const ILogFilter& filter) const {
  std::vector<LogEntry> result;
  result.reserve(entries.size());
  for (const auto& e : entries) {
    if (filter.matches(e)) {
      result.push_back(e);
    }
  }
  result.shrink_to_fit();
  return result;
}

std::size_t LogAnalyzer::count(std::span<const LogEntry> entries,
                               const ILogFilter& filter) const {
  std::size_t c = 0;
  for (const auto& e : entries) {
    if (filter.matches(e)) ++c;
  }
  return c;
}
}  // namespace logg
