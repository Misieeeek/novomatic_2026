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

  int totalCents() const {
    return n500 * 500 + n200 * 200 + n100 * 100 + n050 * 50 + n010 * 10;
  }

  bool isEmpty() const {
    return n500 == 0 && n200 == 0 && n100 == 0 && n050 == 0 && n010 == 0;
  }

  Denominations& operator+=(const Denominations& deno) {
    n500 += deno.n500;
    n200 += deno.n200;
    n100 += deno.n100;
    n050 += deno.n050;
    n010 += deno.n010;
    return *this;
  }

  Denominations& operator-=(const Denominations& deno) {
    n500 -= deno.n500;
    n200 -= deno.n200;
    n100 -= deno.n100;
    n050 -= deno.n050;
    n010 -= deno.n010;
    return *this;
  }

  friend Denominations operator+(Denominations deno1,
                                 const Denominations& deno2) {
    deno1 += deno2;
    return deno1;
  }
  friend bool operator==(const Denominations& deno1,
                         const Denominations& deno2) {
    return deno1.n500 == deno2.n500 && deno1.n200 == deno2.n200 &&
           deno1.n100 == deno2.n100 && deno1.n050 == deno2.n050 &&
           deno1.n010 == deno2.n010;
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
