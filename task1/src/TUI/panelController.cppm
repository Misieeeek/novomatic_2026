module;

#include <string>
#include <vector>

export module TicketMachine.PanelController;

import TicketMachine.User;
import TicketMachine.Ticket;
import TicketMachine.Order;
import TicketMachine.Pricing;

export namespace ticket {

class PanelController {
 public:
  PanelController(User& user, IPricingStrategy& pricing)
      : user_(user), pricing_(pricing) {}

  void onBuy();
  void onPay();
  void onCancelPayment();
  void onAcknowledge();
  void onTimeoutAcknowledge();
  void endSession();

  bool insertCoin500();
  bool insertCoin200();
  bool insertCoin100();
  bool insertCoin050();
  bool insertCoin010();
  bool removeCoin500();
  bool removeCoin200();
  bool removeCoin100();
  bool removeCoin050();
  bool removeCoin010();

  const std::string& firstName() const { return firstName_; }
  std::string& firstNameMut() { return firstName_; }
  const std::string& lastName() const { return lastName_; }
  std::string& lastNameMut() { return lastName_; }
  int& ticketTypeIndexMut() { return ticketTypeIndex_; }
  int ticketTypeIndex() const { return ticketTypeIndex_; }
  const std::vector<std::string>& ticketLabels() const { return ticketLabels_; }
  std::vector<std::string>& ticketLabelsMut() { return ticketLabels_; }
  const std::string& errorMsg() const { return errorMsg_; }
  const Denominations& wallet() const { return wallet_; }
  const Denominations& inserted() const { return inserted_; }
  double currentPrice() const;

  User& user() { return user_; }
  const User& user() const { return user_; }

 private:
  TicketType selectedType() const;
  bool moveCoin(int& from, int& to);

  User& user_;
  IPricingStrategy& pricing_;
  std::string firstName_;
  std::string lastName_;
  int ticketTypeIndex_ = 0;
  std::vector<std::string> ticketLabels_{"Fare ticket (5.0 zl)",
                                         "Half-price ticket (2.5 zl)"};
  std::string errorMsg_;
  Denominations wallet_{2, 3, 5, 5, 5};
  Denominations inserted_{};
};

}  // namespace ticket
