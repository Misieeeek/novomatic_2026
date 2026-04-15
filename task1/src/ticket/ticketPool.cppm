module;

#include <atomic>

export module TicketMachine.Pool;

export namespace ticket {
class TicketPool {
 public:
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
