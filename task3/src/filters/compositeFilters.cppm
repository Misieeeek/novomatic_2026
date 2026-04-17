module;

#include <algorithm>
#include <memory>
#include <vector>

export module Logger.CompositeFilter;

import Logger.ILogFilter;
import Logger.LogLevel;
import Logger.LogEntry;

export namespace logg {

class AndFilter final : public ILogFilter {
 public:
  explicit AndFilter(std::vector<std::shared_ptr<ILogFilter>> filters);
  void add(std::shared_ptr<ILogFilter> filter);

  [[nodiscard]] bool matches(const LogEntry& entry) const override;
  [[nodiscard]] bool empty() const noexcept { return filters_.empty(); }

 private:
  std::vector<std::shared_ptr<ILogFilter>> filters_;
};

class OrFilter final : public ILogFilter {
 public:
  explicit OrFilter(std::vector<std::shared_ptr<ILogFilter>> filters);
  void add(std::shared_ptr<ILogFilter> filter);

  [[nodiscard]] bool matches(const LogEntry& entry) const override;
  [[nodiscard]] bool empty() const noexcept { return filters_.empty(); }

 private:
  std::vector<std::shared_ptr<ILogFilter>> filters_;
};

class NotFilter final : public ILogFilter {
 public:
  explicit NotFilter(std::shared_ptr<ILogFilter> inner);

  [[nodiscard]] bool matches(const LogEntry& entry) const override;

 private:
  std::shared_ptr<ILogFilter> inner_;
};
}  // namespace logg
