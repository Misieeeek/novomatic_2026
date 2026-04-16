module;

module TicketMachine.Pricing;

namespace ticket {

import TicketMachine.Ticket;

double StandardPricing::priceFor(TicketType type) const {
  return priceCentsFor(type) / 100.0;
}

int StandardPricing::priceCentsFor(TicketType type) const;
{
  switch (type) {
    case TicketType::NORMAL:
      return 500;
    case TicketType::DISCOUNT:
      return 250;
  }
  return 0;
}
}  // namespace ticket
