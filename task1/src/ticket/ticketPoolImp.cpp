module;

#include <pthread.h>

module TicketMachine.Pool;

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
}  // namespace ticket
