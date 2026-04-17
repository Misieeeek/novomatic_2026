module;

#include <memory>
#include <vector>

module Logger.FilterFactory;

import Logger.LevelFilter;
import Logger.SourceFilter;
import Logger.MessageFilter;
import Logger.TimeRangeFilter;
import Logger.CompositeFilter;
import Logger.FilterCriteria;
import Logger.LogEntry;

namespace logg {

namespace {
class MatchAllFilter final : public ILogFilter {
 public:
  [[nodiscard]] bool matches(const LogEntry&) const override { return true; }
};
}  // namespace

std::shared_ptr<ILogFilter> FilterFactory::createFrom(
    const FilterCriteria& criteria) const {
  std::vector<std::shared_ptr<ILogFilter>> parts;

  if (!criteria.levels.empty()) {
    parts.push_back(std::make_shared<LevelFilter>(criteria.levels));
  }
  if (!criteria.sources.empty()) {
    parts.push_back(std::make_shared<SourceFilter>(
        criteria.sources, criteria.sourceCaseSensitive));
  }
  if (criteria.messagePattern.has_value()) {
    MessageFilterOptions opts{
        .pattern = *criteria.messagePattern,
        .caseSensitive = criteria.caseSensitive,
        .useRegex = criteria.useRegex,
        .wholeWord = criteria.wholeWord,
    };
    parts.push_back(std::make_shared<MessageFilter>(std::move(opts)));
  }
  if (criteria.timeFrom.has_value() || criteria.timeTo.has_value()) {
    parts.push_back(
        std::make_shared<TimeRangeFilter>(criteria.timeFrom, criteria.timeTo));
  }

  std::shared_ptr<ILogFilter> combined;
  if (parts.empty()) {
    combined = std::make_shared<MatchAllFilter>();
  } else if (criteria.anyMatch) {
    combined = std::make_shared<OrFilter>(std::move(parts));
  } else {
    combined = std::make_shared<AndFilter>(std::move(parts));
  }

  if (criteria.invertMatch) {
    combined = std::make_shared<NotFilter>(std::move(combined));
  }
  return combined;
}
}  // namespace logg
