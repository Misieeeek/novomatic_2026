module;
#include <string>

export module TicketMachine.Order;

import TicketMachine.Ticket;

export namespace ticket {

class TicketOrder {
 public:
  TicketOrder() = default;
  TicketOrder(std::string firstName, std::string lastName, TicketType type)
      : firstName_(std::move(firstName)),
        lastName_(std::move(lastName)),
        type_(type) {}

  bool isValid() const;
  std::string summary() const;
  const std::string& getFirstName() const { return firstName_; }
  const std::string& getLastName() const { return lastName_; }
  TicketType getType() const { return type_; }

 private:
  std::string firstName_;
  std::string lastName_;
  TicketType type_ = TicketType::NORMAL;
};

}  // namespace ticket
