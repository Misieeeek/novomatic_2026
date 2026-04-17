module;

#include <unordered_set>

export module Logger.LevelFilter;

import Logger.ILogFilter;
import Logger.LogEntry;
import Logger.LogLevel;

export namespace logg {

class LevelFilter final : public ILogFilter {
 public:
  explicit LevelFilter(std::unordered_set<LogLevel> levels);

  [[nodiscard]] bool matches(const LogEntry& entry) const override;

 private:
  std::unordered_set<LogLevel> levels_;
};
}  // namespace logg
