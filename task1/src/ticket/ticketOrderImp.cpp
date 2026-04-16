module;
#include <string>

module TicketMachine.Order;

namespace ticket {

bool TicketOrder::isValid() const {
  return !firstName_.empty() && !lastName_.empty();
}

std::string TicketOrder::summary() const {
  const auto label = (type_ == TicketType::NORMAL) ? "[full-fare ticket]"
                                                   : "[half-price ticket]";
  return firstName_ + " " + lastName_ + " " + label;
}

}  // namespace ticket
