module;

#include <atomic>

export module TicketMachine.Pool;

import TicketMachine.Ticket;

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
  bool tryGiveChange(double changeAmount, const Denominations& inserted,
                     Denominations& outChange);
  Denominations getCoins();

 private:
  TicketPool() = default;
  std::atomic<int> counter_ = 10;

  std::mutex coinMtx_;
  Denominations machineCoins_{10, 10, 10, 10, 10};
};
}  // namespace ticket
