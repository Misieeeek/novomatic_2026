module;

#include <string>
#include <vector>

export module TicketMachine.Order;

import TicketMachine.Ticket;

export namespace ticket {
class TicketOrder {
 public:
  bool isValid() const;
  std::string summary() const;

  const std::string& getFirstName() const;
  const std::string& getLastName() const;
  TicketType getType() const;

 private:
  std::string firstName_;
  std::string lastName_;
  TicketType type_ = TicketType::NORMAL;
};
}  // namespace ticket
