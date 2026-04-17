module;

export module Logger.ILogFilter;

import Logger.LogEntry;

export namespace logg {
class ILogFilter {
 public:
  virtual ~ILogFilter() = default;
  [[nodiscard]] virtual bool matches(const LogEntry& entry) const = 0;
};
}  // namespace logg
