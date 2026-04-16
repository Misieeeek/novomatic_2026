module;
#include <mutex>

export module TicketMachine.CoinRegister;

import TicketMachine.Ticket;
import TicketMachine.ChangeCalculator;

export namespace ticket {

class ICoinRegister {
 public:
  virtual ~ICoinRegister() = default;
  virtual bool settle(int priceCents, const Denominations& inserted,
                      Denominations& outChange) = 0;

  virtual Denominations snapshot() const = 0;
};

class CoinRegister : public ICoinRegister {
 public:
  CoinRegister(IChangeCalculator& calc,
               Denominations initial = {10, 10, 10, 10, 10})
      : calc_(calc), coins_(initial) {}

  bool settle(int priceCents, const Denominations& inserted,
              Denominations& outChange) override;

  Denominations snapshot() const override;

 private:
  IChangeCalculator& calc_;
  mutable std::mutex mtx_;
  Denominations coins_;
};

}  // namespace ticket
