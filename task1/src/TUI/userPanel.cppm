module;

#include <ftxui/component/component.hpp>
#include <ftxui/component/component_base.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>
#include <memory>
#include <string>
#include <unordered_map>

export module TicketMachine.Panel;

import TicketMachine.User;
import TicketMachine.UserFsm;
import TicketMachine.Ticket;
import TicketMachine.PanelController;
import TicketMachine.Pricing;

export namespace ticket {

class UserPanel {
 public:
  UserPanel(User* user, IPricingStrategy& pricing);
  ftxui::Component getComponent() { return component_; }
  std::string getUserID() const { return controller_->user().getUserID(); }

 private:
  struct StatusInfo {
    std::string message;
    ftxui::Color color;
  };
  ftxui::Component buildRootComponent();
  ftxui::Component buildIdleForm();
  ftxui::Component buildPaymentForm();
  ftxui::Component buildAckButtons();
  ftxui::Element renderIdle() const;
  ftxui::Element renderPayment() const;
  ftxui::Element renderStatus() const;
  ftxui::Element renderPurchasedTickets() const;
  ftxui::Element renderWallet() const;
  ftxui::Element withHeader(ftxui::Element content) const;
  static const StatusInfo& infoFor(UserStatus status);

  std::unique_ptr<PanelController> controller_;
  ftxui::Component component_;
  ftxui::Component idleForm_;
  ftxui::Component paymentForm_;
  ftxui::Component btnOk_;
  ftxui::Component btnTimeoutOk_;
  ftxui::Component btnEndSession_;
};

}  // namespace ticket
