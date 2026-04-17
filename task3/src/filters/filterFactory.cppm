module;

#include <memory>

export module Logger.FilterFactory;

import Logger.ILogFilter;
import Logger.LogEntry;
import Logger.FilterCriteria;

export namespace logg {

class FilterFactory {
 public:
  [[nodiscard]] std::shared_ptr<ILogFilter> createFrom(
      const FilterCriteria& criteria) const;
};
}  // namespace logg
