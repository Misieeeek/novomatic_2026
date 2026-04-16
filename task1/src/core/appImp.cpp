module;

#include <functional>
#include <new>
#include <typeinfo>

module TicketMachine.App;

import TicketMachine.User;

namespace ticket {

App::App()
    : pool_(10),
      coinRegister_(changeCalc_),
      ticketFactory_(idGen_),
      reservation_(pool_, ticketFactory_),
      userMgr_(idGen_,
               [this] {
                 return UserDeps{reservation_, coinRegister_, pricing_, clock_,
                                 timing_};
               }),
      tui_(userMgr_, pool_, coinRegister_, pricing_, timing_) {}

void App::run() {
  tui_.run();
  shutdown();
}
void App::shutdown() { userMgr_.stopAll(); }

}  // namespace ticket
