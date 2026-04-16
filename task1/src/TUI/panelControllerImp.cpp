module;

#include <utility>

module TicketMachine.PanelController;

import TicketMachine.User;
import TicketMachine.Order;
import TicketMachine.Ticket;

namespace ticket {

TicketType PanelController::selectedType() const {
  return (ticketTypeIndex_ == 0) ? TicketType::NORMAL : TicketType::DISCOUNT;
}

double PanelController::currentPrice() const {
  return pricing_.priceFor(selectedType());
}

void PanelController::onBuy() {
  if (firstName_.empty() || lastName_.empty()) {
    errorMsg_ = "Error: Fill in first name and last name!";
    return;
  }
  errorMsg_ = "";
  user_.triggerBuy(TicketOrder(firstName_, lastName_, selectedType()));
}

void PanelController::onPay() {
  user_.triggerPayment(inserted_);
  inserted_ = {};
}

void PanelController::onCancelPayment() {
  wallet_ += inserted_;
  inserted_ = {};
  user_.cancelPayment();
}

void PanelController::onAcknowledge() {
  wallet_ += user_.claimChange();
  user_.resetToIdle();
}

void PanelController::onTimeoutAcknowledge() {
  wallet_ += inserted_;
  inserted_ = {};
  wallet_ += user_.claimChange();
  user_.resetToIdle();
}

void PanelController::endSession() { user_.cancel(); }

bool PanelController::moveCoin(int& from, int& to) {
  if (from <= 0) return false;
  --from;
  ++to;
  return true;
}

bool PanelController::insertCoin500() {
  return moveCoin(wallet_.n500, inserted_.n500);
}
bool PanelController::insertCoin200() {
  return moveCoin(wallet_.n200, inserted_.n200);
}
bool PanelController::insertCoin100() {
  return moveCoin(wallet_.n100, inserted_.n100);
}
bool PanelController::insertCoin050() {
  return moveCoin(wallet_.n050, inserted_.n050);
}
bool PanelController::insertCoin010() {
  return moveCoin(wallet_.n010, inserted_.n010);
}
bool PanelController::removeCoin500() {
  return moveCoin(inserted_.n500, wallet_.n500);
}
bool PanelController::removeCoin200() {
  return moveCoin(inserted_.n200, wallet_.n200);
}
bool PanelController::removeCoin100() {
  return moveCoin(inserted_.n100, wallet_.n100);
}
bool PanelController::removeCoin050() {
  return moveCoin(inserted_.n050, wallet_.n050);
}
bool PanelController::removeCoin010() {
  return moveCoin(inserted_.n010, wallet_.n010);
}

}  // namespace ticket
