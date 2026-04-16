module;
#include <memory>
#include <unordered_map>

export module TicketMachine.Pricing;

import TicketMachine.Ticket;

export namespace ticket {

class IPricingStrategy {
 public:
  virtual ~IPricingStrategy() = default;
  virtual double priceFor(TicketType type) const = 0;
  virtual int priceCentsFor(TicketType type) const = 0;
};

class StandardPricing : public IPricingStrategy {
 public:
  double priceFor(TicketType type) const override;

  int priceCentsFor(TicketType type) const override;
};

}  // namespace ticket
