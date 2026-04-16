module;

#include <pthread.h>

#include <cmath>
#include <mutex>

module TicketMachine.Pool;

import TicketMachine.Ticket;

namespace ticket {
bool TicketPool::take() {
  int current = counter_.load();
  while (current > 0) {
    if (counter_.compare_exchange_weak(current, current - 1)) {
      return true;
    }
  }

  return false;
}

void TicketPool::release() { ++counter_; }

int TicketPool::available() const { return counter_.load(); }

bool TicketPool::tryGiveChange(double changeAmount,
                               const Denominations& inserted,
                               Denominations& outChange) {
  std::lock_guard lock(coinMtx_);
  Denominations tempPool = machineCoins_;

  tempPool.n500 += inserted.n500;
  tempPool.n200 += inserted.n200;
  tempPool.n100 += inserted.n100;
  tempPool.n050 += inserted.n050;
  tempPool.n010 += inserted.n010;

  int cents = static_cast<int>(std::round(changeAmount * 100));
  Denominations tempChange;

  auto process = [&](int coinValueCents, int& poolCount, int& changeCount) {
    while (cents >= coinValueCents && poolCount > 0) {
      cents -= coinValueCents;
      poolCount--;
      changeCount++;
    }
  };

  process(500, tempPool.n500, tempChange.n500);
  process(200, tempPool.n200, tempChange.n200);
  process(100, tempPool.n100, tempChange.n100);
  process(50, tempPool.n050, tempChange.n050);
  process(10, tempPool.n010, tempChange.n010);

  if (cents == 0) {
    machineCoins_ = tempPool;
    outChange = tempChange;
    return true;
  }
  return false;
}

Denominations TicketPool::getCoins() {
  std::lock_guard lock(coinMtx_);
  return machineCoins_;
}
}  // namespace ticket
