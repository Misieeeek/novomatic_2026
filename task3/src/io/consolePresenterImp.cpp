module;

#include <ostream>
#include <span>

module Logger.ConsolePresenter;

import Logger.LogEntry;

namespace logg {

ConsolePresenter::ConsolePresenter(std::ostream& out) : out_{out} {}

void ConsolePresenter::present(std::span<const LogEntry> entries) {
  for (const auto& e : entries) {
    out_ << e.toString() << '\n';
  }
  out_.flush();
}
}  // namespace logg
