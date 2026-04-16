module;

#include <ftxui/component/component.hpp>
#include <ftxui/component/component_base.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>
#include <string>
#include <vector>

export module TicketMachine.Panel;

import TicketMachine.User;

export namespace ticket {
class UserPanel {
 public:
  explicit UserPanel(User* user) : user_(user) {
    component_ = buildComponent();
  }
  ftxui::Component build();
  std::string getUserID() const;
  ftxui::Component getComponent();
  ftxui::Element buildFormElement(ftxui::Component form);

 private:
  struct StatusInfo_ {
    std::string message_;
    ftxui::Color color_;
  };

  ftxui::Component buildComponent();
  ftxui::Component buildForm();
  ftxui::Component buildDisplay();
  ftxui::Element buildStatusElement();
  ftxui::Element withHeader(ftxui::Element content);
  void onBuy();
  static const StatusInfo_& infoFor(UserStatus status);

  ftxui::Component component_;
  ftxui::Component form_;
  User* user_;
  std::string firstName_;
  std::string lastName_;
  int ticketTypeIndex_ = 0;
  std::vector<std::string> ticketLabels_{"Fare ticket", "Half-price ticket"};
};
}  // namespace ticket
