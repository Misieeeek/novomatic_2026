module;

export module TicketMachine.App;

import TicketMachine.ReservationManager;
import TicketMachine.TUIManager;
import TicketMachine.UserManager;
import TicketMachine.Pool;

export namespace ticket {
class App {
 public:
  App();
  void run();

 private:
  void shutdown();

  ReservationManager& reservMngr_;
  TicketPool& ticketPool_;
  UserManager userMngr_;
  TUIManager tui_;
};
}  // namespace ticket
