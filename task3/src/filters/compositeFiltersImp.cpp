module;

#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

module Logger.CompositeFilter;

import Logger.ILogFilter;
import Logger.LogEntry;

namespace logg {

AndFilter::AndFilter(std::vector<std::shared_ptr<ILogFilter>> filters)
    : filters_{std::move(filters)} {}

void AndFilter::add(std::shared_ptr<ILogFilter> filter) {
  if (filter) filters_.push_back(std::move(filter));
}

bool AndFilter::matches(const LogEntry& entry) const {
  for (const auto& f : filters_) {
    if (!f->matches(entry)) return false;
  }
  return true;
}

OrFilter::OrFilter(std::vector<std::shared_ptr<ILogFilter>> filters)
    : filters_{std::move(filters)} {}

void OrFilter::add(std::shared_ptr<ILogFilter> filter) {
  if (filter) filters_.push_back(std::move(filter));
}

bool OrFilter::matches(const LogEntry& entry) const {
  if (filters_.empty()) return false;
  for (const auto& f : filters_) {
    if (f->matches(entry)) return true;
  }
  return false;
}

NotFilter::NotFilter(std::shared_ptr<ILogFilter> inner)
    : inner_{std::move(inner)} {
  if (!inner_) {
    throw std::invalid_argument{"NotFilter: inner must not be null"};
  }
}

bool NotFilter::matches(const LogEntry& entry) const {
  return !inner_->matches(entry);
}
}  // namespace logg
