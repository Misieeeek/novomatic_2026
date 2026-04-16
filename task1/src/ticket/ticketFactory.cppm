module;
#include <chrono>
#include <memory>
#include <string>

export module TicketMachine.TicketFactory;

import TicketMachine.Ticket;
import TicketMachine.Order;
import TicketMachine.Common;

export namespace ticket {

class ITicketFactory {
 public:
  virtual ~ITicketFactory() = default;
  virtual Ticket create(const TicketOrder& order) = 0;
};

class TicketFactory : public ITicketFactory {
 public:
  TicketFactory(IIDGenerator& idGen, std::string prefix = "S-")
      : idGen_(idGen), prefix_(std::move(prefix)) {}

  Ticket create(const TicketOrder& order) override;

 private:
  IIDGenerator& idGen_;
  std::string prefix_;
};

}  // namespace ticket
