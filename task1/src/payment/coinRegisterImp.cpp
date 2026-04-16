module;
#include <mutex>

module TicketMachine.CoinRegister;

import TicketMachine.Ticket;

namespace ticket {

bool CoinRegister::settle(int priceCents, const Denominations& inserted,
                          Denominations& outChange) {
  const int insertedCents = inserted.totalCents();
  if (insertedCents < priceCents) return false;

  const int changeCents = insertedCents - priceCents;

  std::lock_guard lock(mtx_);
  const Denominations availableForChange = coins_ + inserted;
  Denominations change;
  if (!calc_.tryCompute(changeCents, availableForChange, change)) {
    return false;
  }

  coins_ = availableForChange;
  coins_ -= change;
  outChange = change;
  return true;
}

Denominations CoinRegister::snapshot() const {
  std::lock_guard lock(mtx_);
  return coins_;
}

}  // namespace ticket
