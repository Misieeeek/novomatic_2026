module;

#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>
#include <locale>
#include <string>
#include <unordered_map>

module TicketMachine.Panel;

import TicketMachine.Ticket;
import TicketMachine.User;
import TicketMachine.Order;

namespace ticket {
ftxui::Component UserPanel::buildForm() {
  using namespace ftxui;
  auto inputFirstName = Input(&firstName_, "First name");
  auto inputLastName = Input(&lastName_, "Last name");

  auto radioOpts = RadioboxOption::Simple();
  auto radio = Radiobox(&ticketLabels_, &ticketTypeIndex_);

  auto btnOpts = ButtonOption::Simple();
  auto btn = Button("Buy ticket", [this] { onBuy(); }, btnOpts);

  auto form = Container::Vertical({inputFirstName, inputLastName, radio, btn});

  return Renderer(form, [this, form] {
    auto status = user_->getStatus();
    if (status == UserStatus::IDLE) return buildFormElement(form);
    return buildStatusElement();
  });
}

ftxui::Component UserPanel::buildDisplay() {
  using namespace ftxui;
  return Renderer([] { return text(""); });
}

ftxui::Element UserPanel::buildFormElement(ftxui::Component form) {
  using namespace ftxui;
  return vbox(Elements{
             text(user_->getUserID()) | bold,
             separator(),
             form->Render(),
             separator(),
             hbox({
                 text("Time left: "),
                 text(std::to_string(user_->secondLeft()) + "s") |
                     color(Color::Yellow),
             }),
         }) |
         border;
}

ftxui::Element UserPanel::withHeader(ftxui::Element content) {
  using namespace ftxui;
  return vbox(Elements{text(user_->getUserID()) | bold, separator(),
                       std::move(content)}) |
         border;
}

ftxui::Element UserPanel::buildStatusElement() {
  using namespace ftxui;
  const auto& info = infoFor(user_->getStatus());
  return withHeader(text(info.message_) | color(info.color_));
}

void UserPanel::onBuy() {
  TicketType selectedType =
      (ticketTypeIndex_ == 0) ? TicketType::NORMAL : TicketType::DISCOUNT;

  TicketOrder order(firstName_, lastName_, selectedType);

  if (!order.isValid()) {
    return;
  }
  user_->triggerBuy(std::move(order));
}

ftxui::Component UserPanel::getComponent() { return component_; }

std::string UserPanel::getUserID() const { return user_->getUserID(); }

const UserPanel::StatusInfo_& UserPanel::infoFor(UserStatus status) {
  static const std::unordered_map<UserStatus, StatusInfo_> map = {
      {UserStatus::IDLE, {"...", ftxui::Color::GrayLight}},
      {UserStatus::WAITING, {"Waiting...", ftxui::Color::Yellow}},
      {UserStatus::BUYING, {"Processing payment...", ftxui::Color::Blue}},
      {UserStatus::DONE, {"Succesful payment", ftxui::Color::Green}},
      {UserStatus::ERROR, {"Error - no available tickets", ftxui::Color::Red}},
      {UserStatus::EXPIRED, {"Session expired", ftxui::Color::RedLight}}};
  return map.at(status);
}

ftxui::Component UserPanel::buildComponent() {
  using namespace ftxui;

  auto inputFirst = Input(&firstName_, "First name");
  auto inputLast = Input(&lastName_, "Last name");
  auto radio = Radiobox(&ticketLabels_, &ticketTypeIndex_);
  auto btn = Button("Buy ticket", [this] { onBuy(); }, ButtonOption::Simple());

  auto btnCancel =
      Button("Cancel", [this] { user_->cancel(); }, ButtonOption::Simple());

  auto form = Container::Vertical({inputFirst, inputLast, radio, btn});
  auto layout = Container::Vertical({form, btnCancel});

  return Renderer(layout, [this, form, btnCancel] {
    Element mainContent;
    if (user_->getStatus() == UserStatus::IDLE) {
      mainContent = buildFormElement(form);
    } else {
      mainContent = buildStatusElement();
    }

    return vbox({mainContent | flex, separator(),
                 btnCancel->Render() | color(Color::Red) | xflex});
  });
}
}  // namespace ticket
