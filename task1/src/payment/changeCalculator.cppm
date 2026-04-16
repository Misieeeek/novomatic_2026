module;

export module TicketMachine.ChangeCalculator;

import TicketMachine.Ticket;

export namespace ticket {

class IChangeCalculator {
 public:
  virtual ~IChangeCalculator() = default;

  virtual bool tryCompute(int amountCents, const Denominations& available,
                          Denominations& out) const = 0;
};

class GreedyChangeCalculator : public IChangeCalculator {
 public:
  bool tryCompute(int amountCents, const Denominations& available,
                  Denominations& out) const override;
};

}  // namespace ticket
