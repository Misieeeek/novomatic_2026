module;

#include <array>
#include <cstddef>

export module TicketMachine.UserFsm;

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

constexpr bool isAcknowledgeable(UserStatus s) {
  return s == UserStatus::DONE || s == UserStatus::ERROR ||
         s == UserStatus::PAYMENT_REJECTED || s == UserStatus::PAYMENT_TIMEOUT;
}

constexpr bool isTerminal(UserStatus s) { return s == UserStatus::EXPIRED; }

}  // namespace ticket
