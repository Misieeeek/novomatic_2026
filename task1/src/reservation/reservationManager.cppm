module;
#include <optional>
#include <shared_mutex>
#include <string>
#include <unordered_map>

export module TicketMachine.ReservationManager;

import TicketMachine.Order;
import TicketMachine.Ticket;
import TicketMachine.Pool;
import TicketMachine.TicketFactory;

export namespace ticket {

class IReservationManager {
 public:
  virtual ~IReservationManager() = default;
  virtual bool tryReserve(const std::string& userID,
                          const TicketOrder& order) = 0;
  virtual std::optional<Ticket> commit(const std::string& userID) = 0;
  virtual void release(const std::string& userID) = 0;
  virtual bool isBusy() = 0;
};

class ReservationManager : public IReservationManager {
 public:
  ReservationManager(ITicketPool& pool, ITicketFactory& factory)
      : pool_(pool), factory_(factory) {}

  bool tryReserve(const std::string& userID, const TicketOrder& order) override;
  std::optional<Ticket> commit(const std::string& userID) override;
  void release(const std::string& userID) override;
  bool isBusy() override;

 private:
  ITicketPool& pool_;
  ITicketFactory& factory_;
  std::unordered_map<std::string, TicketOrder> pending_;
  mutable std::shared_mutex mtx_;
};

}  // namespace ticket
