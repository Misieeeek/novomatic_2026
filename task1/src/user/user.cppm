module;

#include <chrono>
#include <condition_variable>
#include <stop_token>
#include <string>
#include <thread>

export module TicketMachine.User;

import TicketMachine.Order;

export namespace ticket {

enum class UserStatus { IDLE, WAITING, BUYING, DONE, ERROR, EXPIRED };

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
  int secondLeft() const;
  void cancel();

 private:
  void run(std::stop_token st);
  bool waitForTrigger(std::stop_token& st);
  bool tryReserve(std::stop_token& st);
  void finalize(std::stop_token& st);

  std::string userID_;
  TicketOrder order_;
  UserStatus status_ = UserStatus::IDLE;
  std::jthread thread_;

  std::mutex cvMtx_;
  std::condition_variable cv_;
  bool buyTriggered_ = false;
  std::chrono::steady_clock::time_point createdAt_ =
      std::chrono::steady_clock::now();
};
}  // namespace ticket
