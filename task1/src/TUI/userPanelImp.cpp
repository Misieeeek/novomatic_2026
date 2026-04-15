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

  return Container::Vertical({inputFirstName, inputLastName, radio, btn});
}

ftxui::Component UserPanel::buildDisplay() {
  using namespace ftxui;
  return Renderer([] { return text(""); });
}

ftxui::Element UserPanel::buildFormElement() {
  using namespace ftxui;

  return vbox({
             text(user_->getUserID()) | bold,
             separator(),

             hbox({text("First name:     "),
                   Input(&firstName_, "First name")->Render()}),
             hbox({text("Last name: "),
                   Input(&lastName_, "Last name")->Render()}),

             separator(),
             text("Ticket type:"),

             hbox({text("  "),
                   Radiobox(&ticketLabels_, &ticketTypeIndex_)->Render()}),

             separator(),
             hbox({
                 text("Time left: "),
                 text(std::to_string(user_->secondLeft()) + "s") |
                     color(Color::Yellow),
             }),
             separator(),

             Button(
                 "Buy ticket", [this] { onBuy(); }, ButtonOption::Simple())
                 ->Render(),
         }) |
         border;
}

ftxui::Element UserPanel::withHeader(ftxui::Element content) {
  using namespace ftxui;
  return vbox({text(user_->getUserID()) | bold, separator(),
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
}  // namespace ticket
