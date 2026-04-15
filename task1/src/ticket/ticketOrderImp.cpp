module;

#include <string>

module TicketMachine.Order;

namespace ticket {
bool TicketOrder::isValid() const {
  return !firstName_.empty() && !lastName_.empty();
}

std::string TicketOrder::summary() const {
  return firstName_ + " " + lastName_ +
         (type_ == TicketType::NORMAL ? "[half-price ticket]"
                                      : "[full-fare ticket]");
}

const std::string& TicketOrder::getFirstName() const { return firstName_; }

const std::string& TicketOrder::getLastName() const { return lastName_; }

TicketType TicketOrder::getType() const { return type_; }

}  // namespace ticket
