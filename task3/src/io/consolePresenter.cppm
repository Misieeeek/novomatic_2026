module;

#include <ostream>
#include <span>

export module Logger.ConsolePresenter;

import Logger.LogEntry;

export namespace logg {

class ILogPresenter {
 public:
  virtual ~ILogPresenter() = default;
  virtual void present(std::span<const LogEntry> entries) = 0;
};

class ConsolePresenter final : public ILogPresenter {
 public:
  explicit ConsolePresenter(std::ostream& out);

  void present(std::span<const LogEntry> entries) override;

 private:
  std::ostream& out_;
};
}  // namespace logg
