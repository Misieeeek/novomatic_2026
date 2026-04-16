module;

#include <chrono>

module TicketMachine.TicketFactory;

import TicketMachine.Ticket;
import TicketMachine.Order;
import TicketMachine.Common;

namespace ticket {
Ticket TicketFactory::create(const TicketOrder& order) {
  return Ticket{
      .ticketID_ = idGen_.generate(prefix_),
      .firstName_ = order.getFirstName(),
      .lastName_ = order.getLastName(),
      .type_ = order.getType(),
      .time_ = std::chrono::system_clock::now(),
  };
}
}  // namespace ticket
