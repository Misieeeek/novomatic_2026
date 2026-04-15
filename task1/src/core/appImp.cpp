module;

#include <iostream>

module TicketMachine.App;

import TicketMachine.ReservationManager;
import TicketMachine.TUIManager;
import TicketMachine.UserManager;
import TicketMachine.Pool;

namespace ticket {

App::App()
    : reservMngr_(ReservationManager::instance()),
      ticketPool_(TicketPool::instance()),
      userMngr_(),
      tui_(userMngr_) {}

void App::run() {
  tui_.run();
  shutdown();
}

void App::shutdown() { userMngr_.stopAll(); }
}  // namespace ticket
