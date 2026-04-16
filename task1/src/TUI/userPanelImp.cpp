module;

#include <format>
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

ftxui::Component UserPanel::buildComponent() {
  using namespace ftxui;

  auto makeP = [](int* w_val, int* p_val) {
    return Container::Horizontal({Button(
                                      "[-]",
                                      [w_val, p_val] {
                                        if (*p_val > 0) {
                                          (*p_val)--;
                                          (*w_val)++;
                                        }
                                      },
                                      ButtonOption::Simple()),
                                  Button(
                                      "[+]",
                                      [w_val, p_val] {
                                        if (*w_val > 0) {
                                          (*p_val)++;
                                          (*w_val)--;
                                        }
                                      },
                                      ButtonOption::Simple())});
  };

  auto inputFirst = Input(&firstName_, "First name");
  auto inputLast = Input(&lastName_, "Last name");
  auto radio = Radiobox(&ticketLabels_, &ticketTypeIndex_);
  auto btnBuy =
      Button("Proceed to payment", [this] { onBuy(); }, ButtonOption::Simple());

  auto idleContainer =
      Container::Vertical({inputFirst, inputLast, radio, btnBuy});

  auto p500 = makeP(&wallet_.n500, &inserted_.n500);
  auto p200 = makeP(&wallet_.n200, &inserted_.n200);
  auto p100 = makeP(&wallet_.n100, &inserted_.n100);
  auto p050 = makeP(&wallet_.n050, &inserted_.n050);
  auto p010 = makeP(&wallet_.n010, &inserted_.n010);

  auto btnPay =
      Button("Confirm payment", [this] { onPay(); }, ButtonOption::Simple());
  auto btnCancelPay = Button(
      "Cancel payment", [this] { onCancelPayment(); }, ButtonOption::Simple());

  auto paymentContainer =
      Container::Vertical({p500, p200, p100, p050, p010, btnPay, btnCancelPay});

  auto btnOk =
      Button("OK", [this] { onAcknowledge(); }, ButtonOption::Simple());
  auto btnTimeoutOk =
      Button("OK", [this] { onTimeoutAcknowledge(); }, ButtonOption::Simple());
  auto btnCancelSession = Button(
      "End Session", [this] { user_->cancel(); }, ButtonOption::Simple());

  auto layout = Container::Vertical(
      {idleContainer, paymentContainer, btnOk, btnTimeoutOk, btnCancelSession});

  return Renderer(layout, [this, idleContainer, paymentContainer, btnOk,
                           btnTimeoutOk, btnCancelSession] {
    Element mainContent;
    auto status = user_->getStatus();

    if (status == UserStatus::IDLE) {
      mainContent = buildFormElement(idleContainer);
    } else if (status == UserStatus::WAITING_FOR_PAYMENT) {
      mainContent = buildPaymentElement(paymentContainer);
    } else {
      mainContent = buildStatusElement(btnOk, btnTimeoutOk);
    }

    return vbox({mainContent | flex, separator(),
                 btnCancelSession->Render() | color(Color::Red) | xflex});
  });
}

ftxui::Element UserPanel::buildFormElement(ftxui::Component form) {
  using namespace ftxui;

  auto renderW = [](std::string label, int val) {
    return hbox({text(label) | size(WIDTH, EQUAL, 8),
                 text(std::to_string(val)) | center | size(WIDTH, EQUAL, 4)});
  };

  Elements ticketElements;
  auto tickets = user_->getTickets();
  if (!tickets.empty()) {
    ticketElements.push_back(separator());
    ticketElements.push_back(text("--- PURCHASED TICKETS ---") | bold |
                             color(Color::GreenLight) | center);
    for (const auto& t : tickets) {
      std::string typ = (t.type_ == TicketType::NORMAL) ? "Fare" : "Half-price";
      ticketElements.push_back(
          text(std::format("[{}] {} {} - {}", t.ticketID_, t.firstName_,
                           t.lastName_, typ)) |
          color(Color::Cyan));
    }
  }

  return vbox({text(user_->getUserID()) | bold, separator(),
               text("1. My wallet:") | bold, renderW("5.0 zl:", wallet_.n500),
               renderW("2.0 zl:", wallet_.n200),
               renderW("1.0 zl:", wallet_.n100),
               renderW("0.5 zl:", wallet_.n050),
               renderW("0.1 zl:", wallet_.n010), separator(),
               text("2. Ticket info:") | bold, form->ChildAt(0)->Render(),
               form->ChildAt(1)->Render(), form->ChildAt(2)->Render(),
               text(errorMsg_) | color(Color::Red), form->ChildAt(3)->Render(),
               separator(), vbox(ticketElements), separator(),
               hbox({text("Session Time left: "),
                     text(std::to_string(user_->secondLeft()) + "s") |
                         color(Color::Yellow)})}) |
         border;
}

ftxui::Element UserPanel::buildPaymentElement(ftxui::Component paymentForm) {
  using namespace ftxui;
  double price = (ticketTypeIndex_ == 0) ? 5.0 : 2.5;
  double insertedTotal = inserted_.total();

  auto renderP = [](std::string label, int val, Component comp) {
    return hbox({text(label) | size(WIDTH, EQUAL, 8),
                 comp->ChildAt(0)->Render(),
                 text(std::to_string(val)) | center | size(WIDTH, EQUAL, 4),
                 comp->ChildAt(1)->Render()});
  };

  return vbox({text(user_->getUserID()) | bold, separator(),
               text("--- PAYMENT ---") | bold | center,
               text("To pay: " + std::format("{:.2f} zl", price)) |
                   color(Color::Yellow),
               text("Thrown: " + std::format("{:.2f} zl", insertedTotal)) |
                   color(Color::Green),
               separator(), text("Select coins:"),
               renderP("5.0 zl:", inserted_.n500, paymentForm->ChildAt(0)),
               renderP("2.0 zl:", inserted_.n200, paymentForm->ChildAt(1)),
               renderP("1.0 zl:", inserted_.n100, paymentForm->ChildAt(2)),
               renderP("0.5 zl:", inserted_.n050, paymentForm->ChildAt(3)),
               renderP("0.1 zl:", inserted_.n010, paymentForm->ChildAt(4)),
               separator(), paymentForm->ChildAt(5)->Render() | center,
               paymentForm->ChildAt(6)->Render() | center | color(Color::Red),
               separator(),
               hbox({text("Payment Time left: "),
                     text(std::to_string(user_->paymentTimeLeft()) + "s") |
                         color(Color::RedLight)}) |
                   center}) |
         border;
}

ftxui::Element UserPanel::withHeader(ftxui::Element content) {
  using namespace ftxui;
  return vbox({text(user_->getUserID()) | bold, separator(),
               std::move(content)}) |
         border;
}

ftxui::Element UserPanel::buildStatusElement(ftxui::Component okBtn,
                                             ftxui::Component timeoutOkBtn) {
  using namespace ftxui;
  const auto& info = infoFor(user_->getStatus());

  auto status = user_->getStatus();
  if (status == UserStatus::PAYMENT_TIMEOUT) {
    return withHeader(vbox({text(info.message_) | color(info.color_) | center,
                            separator(), timeoutOkBtn->Render() | center}));
  }
  if (status == UserStatus::DONE || status == UserStatus::ERROR ||
      status == UserStatus::PAYMENT_REJECTED) {
    return withHeader(vbox({text(info.message_) | color(info.color_) | center,
                            separator(), okBtn->Render() | center}));
  }

  return withHeader(text(info.message_) | color(info.color_));
}

void UserPanel::onBuy() {
  if (firstName_.empty() || lastName_.empty()) {
    errorMsg_ = "Error: Fill in first name and last name!";
    return;
  }
  errorMsg_ = "";
  TicketType selectedType =
      (ticketTypeIndex_ == 0) ? TicketType::NORMAL : TicketType::DISCOUNT;
  TicketOrder order(firstName_, lastName_, selectedType);
  user_->triggerBuy(std::move(order));
}

void UserPanel::onPay() {
  user_->triggerPayment(inserted_);
  inserted_ = {0, 0, 0, 0, 0};
}

void UserPanel::onCancelPayment() {
  wallet_.n500 += inserted_.n500;
  wallet_.n200 += inserted_.n200;
  wallet_.n100 += inserted_.n100;
  wallet_.n050 += inserted_.n050;
  wallet_.n010 += inserted_.n010;
  inserted_ = {0, 0, 0, 0, 0};
  user_->cancelPayment();
}

void UserPanel::onAcknowledge() {
  auto change = user_->claimChange();

  wallet_.n500 += change.n500;
  wallet_.n200 += change.n200;
  wallet_.n100 += change.n100;
  wallet_.n050 += change.n050;
  wallet_.n010 += change.n010;

  user_->resetToIdle();
}

void UserPanel::onTimeoutAcknowledge() {
  wallet_.n500 += inserted_.n500;
  wallet_.n200 += inserted_.n200;
  wallet_.n100 += inserted_.n100;
  wallet_.n050 += inserted_.n050;
  wallet_.n010 += inserted_.n010;
  inserted_ = {0, 0, 0, 0, 0};
  user_->resetToIdle();
}

ftxui::Component UserPanel::getComponent() { return component_; }
std::string UserPanel::getUserID() const { return user_->getUserID(); }

const UserPanel::StatusInfo_& UserPanel::infoFor(UserStatus status) {
  static const std::unordered_map<UserStatus, StatusInfo_> map = {
      {UserStatus::IDLE, {"...", ftxui::Color::GrayLight}},
      {UserStatus::WAITING_FOR_TICKET,
       {"No tickets available. Waiting...", ftxui::Color::Yellow}},
      {UserStatus::WAITING_FOR_PAYMENT, {"", ftxui::Color::White}},
      {UserStatus::BUYING, {"Processing payment...", ftxui::Color::Blue}},
      {UserStatus::DONE, {"SUCCESS! Ticket printed.", ftxui::Color::Green}},
      {UserStatus::ERROR,
       {"Error - Transaction interrupted", ftxui::Color::Red}},
      {UserStatus::PAYMENT_REJECTED,
       {"Rejected: No change / Amount mismatch", ftxui::Color::Red}},
      {UserStatus::PAYMENT_TIMEOUT,
       {"Payment Time Out! Reservation cancelled.", ftxui::Color::RedLight}},
      {UserStatus::EXPIRED, {"Session expired", ftxui::Color::RedLight}}};
  return map.at(status);
}

}  // namespace ticket
