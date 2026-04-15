module;

#include <atomic>

export module TicketMachine.Pool;

namespace ticket {
class TicketPool {
  static TicketPool& instance() {
    static TicketPool inst;
    return inst;
  }
  bool take();
  void release();
  int available() const;

 private:
  TicketPool() = default;

  std::atomic<int> counter_ = 10;
};
}  // namespace ticket
