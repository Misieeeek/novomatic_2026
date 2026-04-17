module;

#include <string>
#include <vector>

export module Logger.SourceFilter;

import Logger.ILogFilter;
import Logger.LogEntry;

export namespace logg {

class SourceFilter final : public ILogFilter {
 public:
  SourceFilter(std::vector<std::string> sources, bool caseSensitive);

  [[nodiscard]] bool matches(const LogEntry& entry) const override;

 private:
  std::vector<std::string> sources_;
  bool caseSensitive_;
};
}  // namespace logg
