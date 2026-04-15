module;

#include <atomic>
#include <chrono>
#include <format>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>
#include <string_view>

module TicketMachine.ReservationManager;

import TicketMachine.Pool;

namespace ticket {

bool ReservationManager::tryReserve(const std::string& userID,
                                    const TicketOrder& order) {
  std::unique_lock lock(mtx_);

  if (pending_.contains(userID)) {
    return false;
  }

  if (!TicketPool::instance().take()) {
    return false;
  }

  pending_.emplace(userID, order);
  return true;
}

std::optional<Ticket> ReservationManager::commit(const std::string& userID) {
  std::unique_lock lock(mtx_);

  auto it = pending_.find(userID);
  if (it == pending_.end()) {
    return std::nullopt;
  }

  Ticket ticket{
      .ticketID_ = generateID(),
      .firstName_ = it->second.getFirstName(),
      .lastName_ = it->second.getLastName(),
      .type_ = it->second.getType(),
      .time_ = std::chrono::system_clock::now(),
  };

  pending_.erase(it);
  return ticket;
}

void ReservationManager::release(const std::string& userID) {
  std::unique_lock lock(mtx_);
  if (pending_.erase(userID) > 0) {
    TicketPool::instance().release();
  }
}

bool ReservationManager::isBusy() {
  std::shared_lock lock(mtx_);
  return !pending_.empty();
}

static std::string generateID() {
  static std::atomic<uint64_t> counter{0};
  return std::format("S-{}", ++counter);
}
}  // namespace ticket
