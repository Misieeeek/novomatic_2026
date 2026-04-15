module;

#include <optional>
#include <shared_mutex>
#include <string>
#include <unordered_map>

export module TicketMachine.ReservationManager;

import TicketMachine.Order;
import TicketMachine.Ticket;

export namespace ticket {
class ReservationManager {
 public:
  static ReservationManager& instance() {
    static ReservationManager instance;
    return instance;
  }

  bool tryReserve(const std::string& userID, const TicketOrder& order);
  std::optional<Ticket> commit(const std::string& userID);
  void release(const std::string& userID);
  bool isBusy();

 private:
  ReservationManager() = default;
  static std::string generateID();
  std::unordered_map<std::string, TicketOrder> pending_;
  std::shared_mutex mtx_;
};
}  // namespace ticket
