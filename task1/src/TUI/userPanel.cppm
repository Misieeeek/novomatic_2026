module;

#include <ftxui/component/component.hpp>
#include <ftxui/component/component_base.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>
#include <string>
#include <vector>

export module TicketMachine.Panel;

import TicketMachine.User;
import TicketMachine.Ticket;

export namespace ticket {
class UserPanel {
 public:
  explicit UserPanel(User* user) : user_(user) {
    component_ = buildComponent();
  }
  ftxui::Component getComponent();
  std::string getUserID() const;

 private:
  struct StatusInfo_ {
    std::string message_;
    ftxui::Color color_;
  };

  ftxui::Component buildComponent();
  ftxui::Element buildFormElement(ftxui::Component form);
  ftxui::Element buildPaymentElement(ftxui::Component paymentForm);
  ftxui::Element buildStatusElement(ftxui::Component okBtn,
                                    ftxui::Component timeoutOkBtn);
  ftxui::Element withHeader(ftxui::Element content);

  void onBuy();
  void onPay();
  void onCancelPayment();
  void onAcknowledge();
  void onTimeoutAcknowledge();
  static const StatusInfo_& infoFor(UserStatus status);

  ftxui::Component component_;
  User* user_;
  std::string firstName_;
  std::string lastName_;
  int ticketTypeIndex_ = 0;
  std::vector<std::string> ticketLabels_{"Fare ticket (5.0 zl)",
                                         "Half-price ticket (2.5 zl)"};

  std::string errorMsg_;

  Denominations wallet_{2, 3, 5, 5, 5};
  Denominations inserted_{0, 0, 0, 0, 0};
};
}  // namespace ticket
