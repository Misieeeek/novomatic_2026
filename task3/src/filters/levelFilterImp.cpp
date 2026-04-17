module;

#include <memory>
#include <stdexcept>
#include <unordered_set>
#include <utility>

module Logger.LevelFilter;

import Logger.LogLevel;
import Logger.LogEntry;

namespace logg {
LevelFilter::LevelFilter(std::unordered_set<LogLevel> levels)
    : levels_{std::move(levels)} {}

bool LevelFilter::matches(const LogEntry& entry) const {
  return levels_.contains(entry.level());
}
}  // namespace logg
