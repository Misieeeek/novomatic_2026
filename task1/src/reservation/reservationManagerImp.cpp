module;
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>

module TicketMachine.ReservationManager;

import TicketMachine.Ticket;

namespace ticket {

bool ReservationManager::tryReserve(const std::string& userID,
                                    const TicketOrder& order) {
  std::unique_lock lock(mtx_);
  if (pending_.contains(userID)) return false;
  if (!pool_.take()) return false;
  pending_.emplace(userID, order);
  return true;
}

std::optional<Ticket> ReservationManager::commit(const std::string& userID) {
  std::unique_lock lock(mtx_);
  auto it = pending_.find(userID);
  if (it == pending_.end()) return std::nullopt;
  Ticket ticket = factory_.create(it->second);
  pending_.erase(it);
  return ticket;
}

void ReservationManager::release(const std::string& userID) {
  std::unique_lock lock(mtx_);
  if (pending_.erase(userID) > 0) {
    pool_.release();
  }
}

bool ReservationManager::isBusy() {
  std::shared_lock lock(mtx_);
  return !pending_.empty();
}

}  // namespace ticket
