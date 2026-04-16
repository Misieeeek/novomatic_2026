module;

#include <memory>
#include <typeinfo>

export module TicketMachine.App;

import TicketMachine.Common;
import TicketMachine.Pool;
import TicketMachine.ChangeCalculator;
import TicketMachine.CoinRegister;
import TicketMachine.Pricing;
import TicketMachine.TicketFactory;
import TicketMachine.ReservationManager;
import TicketMachine.UserManager;
import TicketMachine.TUIManager;

export namespace ticket {

class App {
 public:
  App();
  void run();

 private:
  void shutdown();

  SteadyClock clock_;
  SequentialIDGenerator idGen_;
  StandardPricing pricing_;
  GreedyChangeCalculator changeCalc_;
  TicketPool pool_;
  CoinRegister coinRegister_;
  TicketFactory ticketFactory_;
  ReservationManager reservation_;

  TimingConfig timing_{};
  UserManager userMgr_;
  TUIManager tui_;
};

}  // namespace ticket
