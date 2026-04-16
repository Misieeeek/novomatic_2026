module;

#include <chrono>
#include <string>

export module TicketMachine.Ticket;

export namespace ticket {
using std::chrono::system_clock;
using std::chrono::time_point;

enum class TicketType { NORMAL, DISCOUNT };

struct Denominations {
  int n500 = 0;
  int n200 = 0;
  int n100 = 0;
  int n050 = 0;
  int n010 = 0;

  double total() const {
    return n500 * 5.0 + n200 * 2.0 + n100 * 1.0 + n050 * 0.5 + n010 * 0.1;
  }
};

struct Ticket {
  std::string ticketID_;
  std::string firstName_;
  std::string lastName_;
  TicketType type_ = TicketType::NORMAL;
  time_point<system_clock> time_;
};
}  // namespace ticket
