module;
#include <atomic>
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
import TicketMachine.UserFsm;
import TicketMachine.ReservationManager;
import TicketMachine.CoinRegister;
import TicketMachine.Pricing;
import TicketMachine.Common;

export namespace ticket {

struct UserDeps {
  IReservationManager& reservation;
  ICoinRegister& coinRegister;
  IPricingStrategy& pricing;
  IClock& clock;
  TimingConfig timing{};
};

class IUserReadView {
 public:
  virtual ~IUserReadView() = default;
  virtual UserStatus getStatus() const = 0;
  virtual const std::string& getUserID() const = 0;
  virtual std::vector<Ticket> getTickets() const = 0;
  virtual int secondLeft() const = 0;
  virtual int paymentTimeLeft() const = 0;
};

class User : public IUserReadView {
 public:
  User(std::string userID, UserDeps deps)
      : userID_(std::move(userID)), deps_(deps), createdAt_(deps.clock.now()) {}

  User(const User&) = delete;
  User& operator=(const User&) = delete;
  User(User&&) = delete;
  User& operator=(User&&) = delete;

  void start();

  UserStatus getStatus() const override { return status_.load(); }
  const std::string& getUserID() const override { return userID_; }
  std::vector<Ticket> getTickets() const override;
  int secondLeft() const override;
  int paymentTimeLeft() const override;

  void triggerBuy(TicketOrder order);
  void triggerPayment(Denominations coins);
  void cancelPayment();
  void resetToIdle();
  void cancel();
  Denominations claimChange();

 private:
  enum class PaymentPhase { Proceed, Cancelled, TimedOut, Stopped };

  void run(std::stop_token st);
  bool waitForTrigger(std::stop_token& st);
  bool tryReserve(std::stop_token& st);
  PaymentPhase waitForPayment(std::stop_token& st);
  void finalize();
  void rejectAndRelease(const Denominations& refund);

  std::string userID_;
  UserDeps deps_;
  TicketOrder order_;
  Denominations insertedCoins_;
  Denominations returnedChange_{};
  std::atomic<UserStatus> status_{UserStatus::IDLE};
  bool buyTriggered_ = false;
  bool paymentTriggered_ = false;
  bool paymentCancelled_ = false;
  IClock::TimePoint createdAt_;
  IClock::TimePoint paymentStartTime_{};
  std::vector<Ticket> myTickets_;

  mutable std::mutex cvMtx_;
  std::condition_variable cv_;

  std::jthread thread_;
};

}  // namespace ticket
