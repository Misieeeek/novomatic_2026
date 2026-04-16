module;

#include <chrono>
#include <mutex>
#include <stop_token>
#include <string>
#include <thread>

module TicketMachine.User;

import TicketMachine.ReservationManager;

namespace ticket {

void User::start() {
  thread_ = std::jthread([this](std::stop_token st) { run(st); });
}

void User::run(std::stop_token st) {
  if (!waitForTrigger(st)) {
    return;
  }
  if (!tryReserve(st)) {
    return;
  }
  finalize(st);
}

bool User::waitForTrigger(std::stop_token& st) {
  std::unique_lock lock(cvMtx_);

  bool triggered = cv_.wait_for(lock, std::chrono::seconds(60), [this, &st] {
    return buyTriggered_ || st.stop_requested();
  });

  if (!triggered || st.stop_requested()) {
    status_ = UserStatus::EXPIRED;
    return false;
  }

  return true;
}

bool User::tryReserve(std::stop_token& st) {
  std::lock_guard lock(cvMtx_);

  if (!order_.isValid()) {
    status_ = UserStatus::ERROR;
    return false;
  }

  status_ = UserStatus::WAITING;
  if (!ReservationManager::instance().tryReserve(userID_, order_)) {
    status_ = UserStatus::ERROR;
    return false;
  }

  if (st.stop_requested()) {
    ReservationManager::instance().release(userID_);
    return false;
  }

  return true;
}

void User::finalize(std::stop_token& st) {
  status_ = UserStatus::BUYING;
  auto& reserv = ReservationManager::instance();
  if (!st.stop_requested()) {
    reserv.release(userID_);
    return;
  }

  auto ticket = reserv.commit(userID_);
  status_ = ticket.has_value() ? UserStatus::DONE : UserStatus::ERROR;
}

UserStatus User::getStatus() const { return status_; }

const std::string& User::getUserID() const { return userID_; }

void User::triggerBuy(TicketOrder order) {
  {
    std::lock_guard lock(cvMtx_);
    order_ = std::move(order);
    buyTriggered_ = true;
  }
  cv_.notify_one();
}

int User::secondLeft() const {
  using namespace std::chrono;
  auto elapsed =
      duration_cast<seconds>(steady_clock::now() - createdAt_).count();
  return std::max(0LL, 60LL - elapsed);
}

void User::cancel() {
  {
    std::lock_guard lock(cvMtx_);
    status_ = UserStatus::EXPIRED;
  }
  cv_.notify_all();
  thread_.request_stop();
}

}  // namespace ticket
