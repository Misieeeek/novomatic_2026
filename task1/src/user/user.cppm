module;

#include <chrono>
#include <condition_variable>
#include <mutex>
#include <stop_token>
#include <string>
#include <thread>
#include <vector>

export module TicketMachine.User;

import TicketMachine.Order;
import TicketMachine.Ticket;

export namespace ticket {

enum class UserStatus {
  IDLE,
  WAITING_FOR_TICKET,
  WAITING_FOR_PAYMENT,
  BUYING,
  DONE,
  ERROR,
  PAYMENT_REJECTED,
  PAYMENT_TIMEOUT,
  EXPIRED
};

class User {
 public:
  explicit User(std::string userID) : userID_(std::move(userID)) {}

  User(const User&) = delete;
  User& operator=(const User&) = delete;
  User(User&&) = default;
  User& operator=(User&&) = default;

  void start();
  UserStatus getStatus() const;
  const std::string& getUserID() const;
  void triggerBuy(TicketOrder order);
  void triggerPayment(Denominations coins);
  int secondLeft() const;
  int paymentTimeLeft() const;
  void cancel();

  std::vector<Ticket> getTickets() const;
  void cancelPayment();
  void resetToIdle();

  Denominations claimChange();

 private:
  void run(std::stop_token st);
  bool waitForTrigger(std::stop_token& st);
  bool tryReserve(std::stop_token& st);
  int waitForPayment(std::stop_token& st);
  void finalize(std::stop_token& st);

  std::string userID_;
  TicketOrder order_;
  Denominations insertedCoins_;
  Denominations returnedChange_{0, 0, 0, 0, 0};

  UserStatus status_ = UserStatus::IDLE;
  std::jthread thread_;

  mutable std::mutex cvMtx_;
  std::condition_variable cv_;
  bool buyTriggered_ = false;
  bool paymentTriggered_ = false;
  bool paymentCancelled_ = false;

  std::chrono::steady_clock::time_point createdAt_ =
      std::chrono::steady_clock::now();
  std::chrono::steady_clock::time_point paymentStartTime_;

  std::vector<Ticket> myTickets_;
};
}  // namespace ticket
