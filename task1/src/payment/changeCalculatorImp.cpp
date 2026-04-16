module;
#include <utility>

module TicketMachine.ChangeCalculator;

import TicketMachine.Ticket;

namespace ticket {

namespace {
int takeCoins(int& remainingCents, int coinValueCents, int availableCount) {
  int used = 0;
  while (remainingCents >= coinValueCents && used < availableCount) {
    remainingCents -= coinValueCents;
    ++used;
  }
  return used;
}
}  // namespace

bool GreedyChangeCalculator::tryCompute(int amountCents,
                                        const Denominations& available,
                                        Denominations& out) const {
  int remaining = amountCents;
  Denominations used;
  used.n500 = takeCoins(remaining, 500, available.n500);
  used.n200 = takeCoins(remaining, 200, available.n200);
  used.n100 = takeCoins(remaining, 100, available.n100);
  used.n050 = takeCoins(remaining, 50, available.n050);
  used.n010 = takeCoins(remaining, 10, available.n010);
  if (remaining != 0) return false;
  out = used;
  return true;
}

}  // namespace ticket
