module;

#include <iostream>

module TicketMachine.App;

namespace ticket {

App::App() : reservMngr_(ReservationManager::instance()) { loadConfig(); }

void App::run() { std::cout << "Test\n"; }

void App::loadConfig() {}

void App::shutdown() {}
}  // namespace ticket
