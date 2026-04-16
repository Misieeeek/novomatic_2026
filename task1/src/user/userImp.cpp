module;

#include <chrono>
#include <mutex>
#include <stop_token>
#include <string>
#include <thread>

module TicketMachine.User;

import TicketMachine.ReservationManager;
import TicketMachine.Pool;
import TicketMachine.Ticket;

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

    int payStatus = waitForPayment(st);
    if (payStatus == -1) break;
    if (payStatus == 0) continue;
    if (payStatus == 2) continue;

    finalize(st);
  }
}

bool User::waitForTrigger(std::stop_token& st) {
  std::unique_lock lock(cvMtx_);
  auto deadline = createdAt_ + std::chrono::seconds(60);

  bool triggered = cv_.wait_until(lock, deadline, [this, &st] {
    return buyTriggered_ || st.stop_requested();
  });

  if (!triggered || st.stop_requested()) {
    status_ = UserStatus::EXPIRED;
    return false;
  }
  buyTriggered_ = false;
  return true;
}

bool User::tryReserve(std::stop_token& st) {
  std::unique_lock lock(cvMtx_);
  if (!order_.isValid()) {
    status_ = UserStatus::ERROR;
    return false;
  }

  status_ = UserStatus::WAITING_FOR_TICKET;
  while (!st.stop_requested()) {
    if (ReservationManager::instance().tryReserve(userID_, order_)) {
      break;
    }
    lock.unlock();
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    lock.lock();
  }

  if (st.stop_requested()) return false;

  paymentStartTime_ = std::chrono::steady_clock::now();
  status_ = UserStatus::WAITING_FOR_PAYMENT;
  return true;
}

int User::waitForPayment(std::stop_token& st) {
  std::unique_lock lock(cvMtx_);
  auto deadline = paymentStartTime_ + std::chrono::seconds(60);

  bool triggered = cv_.wait_until(lock, deadline, [this, &st] {
    return paymentTriggered_ || paymentCancelled_ || st.stop_requested();
  });

  if (st.stop_requested()) return -1;

  if (!triggered) {
    ReservationManager::instance().release(userID_);
    status_ = UserStatus::PAYMENT_TIMEOUT;
    return 2;
  }

  if (paymentCancelled_) {
    paymentCancelled_ = false;
    ReservationManager::instance().release(userID_);
    status_ = UserStatus::IDLE;
    return 0;
  }

  paymentTriggered_ = false;
  status_ = UserStatus::BUYING;
  return 1;
}

void User::finalize(std::stop_token& st) {
  auto& pool = TicketPool::instance();
  auto& reserv = ReservationManager::instance();

  double price = (order_.getType() == TicketType::NORMAL) ? 5.0 : 2.5;
  double insertedTotal = insertedCoins_.total();

  if (insertedTotal < price) {
    status_ = UserStatus::PAYMENT_REJECTED;
    returnedChange_ = insertedCoins_;
    reserv.release(userID_);
    return;
  }

  double change = insertedTotal - price;
  Denominations changeCoins;

  if (!pool.tryGiveChange(change, insertedCoins_, changeCoins)) {
    status_ = UserStatus::PAYMENT_REJECTED;
    returnedChange_ = insertedCoins_;
    reserv.release(userID_);
    return;
  }

  auto ticket = reserv.commit(userID_);
  if (ticket.has_value()) {
    std::lock_guard lock(cvMtx_);
    myTickets_.push_back(ticket.value());
    returnedChange_ = changeCoins;
    status_ = UserStatus::DONE;
    createdAt_ = std::chrono::steady_clock::now();
  } else {
    returnedChange_ = insertedCoins_;
    status_ = UserStatus::ERROR;
  }
}

Denominations User::claimChange() {
  std::lock_guard lock(cvMtx_);
  Denominations c = returnedChange_;
  returnedChange_ = {0, 0, 0, 0, 0};
  return c;
}

UserStatus User::getStatus() const { return status_; }

const std::string& User::getUserID() const { return userID_; }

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

void User::resetToIdle() {
  std::lock_guard lock(cvMtx_);
  status_ = UserStatus::IDLE;
}

void User::cancel() {
  {
    std::lock_guard lock(cvMtx_);
    status_ = UserStatus::EXPIRED;
  }
  cv_.notify_all();
  thread_.request_stop();
}

int User::secondLeft() const {
  using namespace std::chrono;
  auto elapsed =
      duration_cast<seconds>(steady_clock::now() - createdAt_).count();
  return std::max(0LL, 60LL - elapsed);
}

int User::paymentTimeLeft() const {
  using namespace std::chrono;
  auto elapsed =
      duration_cast<seconds>(steady_clock::now() - paymentStartTime_).count();
  return std::max(0LL, 60LL - elapsed);
}

}  // namespace ticket
