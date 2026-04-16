module;
#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <stop_token>
#include <string>
#include <thread>
#include <utility>
#include <vector>

module TicketMachine.User;

import TicketMachine.Ticket;
import TicketMachine.Order;

namespace ticket {

void User::start() {
  thread_ = std::jthread([this](std::stop_token st) { run(st); });
}

void User::run(std::stop_token st) {
  while (!st.stop_requested()) {
    if (!waitForTrigger(st)) break;
    if (!tryReserve(st)) {
      if (st.stop_requested()) break;
      continue;
    }
    const auto phase = waitForPayment(st);
    if (phase == PaymentPhase::Stopped) break;
    if (phase == PaymentPhase::Cancelled) continue;
    if (phase == PaymentPhase::TimedOut) continue;
    finalize();
  }
}

bool User::waitForTrigger(std::stop_token& st) {
  std::unique_lock lock(cvMtx_);
  const auto deadline = createdAt_ + deps_.timing.userSessionTimeout;
  const bool triggered = cv_.wait_until(lock, deadline, [this, &st] {
    return buyTriggered_ || st.stop_requested();
  });
  if (!triggered || st.stop_requested()) {
    status_.store(UserStatus::EXPIRED);
    return false;
  }
  buyTriggered_ = false;
  return true;
}

bool User::tryReserve(std::stop_token& st) {
  {
    std::lock_guard lock(cvMtx_);
    if (!order_.isValid()) {
      status_.store(UserStatus::ERROR);
      return false;
    }
  }
  status_.store(UserStatus::WAITING_FOR_TICKET);
  while (!st.stop_requested()) {
    if (deps_.reservation.tryReserve(userID_, order_)) break;
    std::this_thread::sleep_for(deps_.timing.reservationRetryDelay);
  }
  if (st.stop_requested()) return false;
  paymentStartTime_ = deps_.clock.now();
  status_.store(UserStatus::WAITING_FOR_PAYMENT);
  return true;
}

User::PaymentPhase User::waitForPayment(std::stop_token& st) {
  std::unique_lock lock(cvMtx_);
  const auto deadline = paymentStartTime_ + deps_.timing.paymentTimeout;
  const bool triggered = cv_.wait_until(lock, deadline, [this, &st] {
    return paymentTriggered_ || paymentCancelled_ || st.stop_requested();
  });
  if (st.stop_requested()) return PaymentPhase::Stopped;
  if (!triggered) {
    deps_.reservation.release(userID_);
    status_.store(UserStatus::PAYMENT_TIMEOUT);
    return PaymentPhase::TimedOut;
  }
  if (paymentCancelled_) {
    paymentCancelled_ = false;
    deps_.reservation.release(userID_);
    status_.store(UserStatus::IDLE);
    return PaymentPhase::Cancelled;
  }
  paymentTriggered_ = false;
  status_.store(UserStatus::BUYING);
  return PaymentPhase::Proceed;
}

void User::rejectAndRelease(const Denominations& refund) {
  {
    std::lock_guard lock(cvMtx_);
    returnedChange_ = refund;
  }
  deps_.reservation.release(userID_);
  status_.store(UserStatus::PAYMENT_REJECTED);
}

void User::finalize() {
  const int priceCents = deps_.pricing.priceCentsFor(order_.getType());
  Denominations inserted;
  {
    std::lock_guard lock(cvMtx_);
    inserted = insertedCoins_;
  }
  Denominations change;
  if (!deps_.coinRegister.settle(priceCents, inserted, change)) {
    rejectAndRelease(inserted);
    return;
  }
  auto ticket = deps_.reservation.commit(userID_);
  if (!ticket.has_value()) {
    rejectAndRelease(inserted);
    status_.store(UserStatus::ERROR);
    return;
  }
  std::lock_guard lock(cvMtx_);
  myTickets_.push_back(*ticket);
  returnedChange_ = change;
  createdAt_ = deps_.clock.now();
  status_.store(UserStatus::DONE);
}

Denominations User::claimChange() {
  std::lock_guard lock(cvMtx_);
  Denominations c = returnedChange_;
  returnedChange_ = {};
  return c;
}

std::vector<Ticket> User::getTickets() const {
  std::lock_guard lock(cvMtx_);
  return myTickets_;
}

void User::triggerBuy(TicketOrder order) {
  {
    std::lock_guard lock(cvMtx_);
    order_ = std::move(order);
    buyTriggered_ = true;
  }
  cv_.notify_one();
}

void User::triggerPayment(Denominations coins) {
  {
    std::lock_guard lock(cvMtx_);
    insertedCoins_ = coins;
    paymentTriggered_ = true;
  }
  cv_.notify_one();
}

void User::cancelPayment() {
  {
    std::lock_guard lock(cvMtx_);
    paymentCancelled_ = true;
  }
  cv_.notify_one();
}

void User::resetToIdle() { status_.store(UserStatus::IDLE); }

void User::cancel() {
  status_.store(UserStatus::EXPIRED);
  cv_.notify_all();
  thread_.request_stop();
}

int User::secondLeft() const {
  using namespace std::chrono;
  const auto total = deps_.timing.userSessionTimeout.count();
  const auto elapsed =
      duration_cast<seconds>(deps_.clock.now() - createdAt_).count();
  return static_cast<int>(std::max<long long>(0, total - elapsed));
}

int User::paymentTimeLeft() const {
  using namespace std::chrono;
  const auto total = deps_.timing.paymentTimeout.count();
  const auto elapsed =
      duration_cast<seconds>(deps_.clock.now() - paymentStartTime_).count();
  return static_cast<int>(std::max<long long>(0, total - elapsed));
}

}  // namespace ticket
