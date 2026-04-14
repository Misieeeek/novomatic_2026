module;

export module TicketMachine.App;

import TicketMachine.ReservationManager;

export namespace ticket {
class App {
 public:
  App();

  void run();

 private:
  void loadConfig();
  void shutdown();

  ReservationManager& reservMngr_;
};
}  // namespace ticket
