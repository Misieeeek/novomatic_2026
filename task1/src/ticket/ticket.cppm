module;

#include <chrono>
#include <string>

export module TicketMachine.Ticket;

export namespace ticket {
using std::chrono::system_clock;
using std::chrono::time_point;

enum class TicketType { NORMAL, DISCOUNT };

struct Ticket {
  std::string ticketID_;
  std::string firstName_;
  std::string lastName_;
  TicketType type_ = TicketType::NORMAL;
  time_point<system_clock> time_;
};
}  // namespace ticket
