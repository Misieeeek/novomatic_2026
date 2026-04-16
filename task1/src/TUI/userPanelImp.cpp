module;

#include <format>
#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

module TicketMachine.Panel;

import TicketMachine.User;
import TicketMachine.UserFsm;
import TicketMachine.Ticket;
import TicketMachine.PanelController;

namespace ticket {

namespace {

ftxui::Component makeCoinButtons(std::function<void()> minus,
                                 std::function<void()> plus) {
  using namespace ftxui;
  return Container::Horizontal({
      Button("[-]", std::move(minus), ButtonOption::Simple()),
      Button("[+]", std::move(plus), ButtonOption::Simple()),
  });
}

ftxui::Element walletRow(const std::string& label, int val) {
  using namespace ftxui;
  return hbox({text(label) | size(WIDTH, EQUAL, 8),
               text(std::to_string(val)) | center | size(WIDTH, EQUAL, 4)});
}

ftxui::Element coinRow(const std::string& label, int val,
                       ftxui::Component comp) {
  using namespace ftxui;
  return hbox({
      text(label) | size(WIDTH, EQUAL, 8),
      comp->ChildAt(0)->Render(),
      text(std::to_string(val)) | center | size(WIDTH, EQUAL, 4),
      comp->ChildAt(1)->Render(),
  });
}

}  // namespace

UserPanel::UserPanel(User* user, IPricingStrategy& pricing)
    : controller_(std::make_unique<PanelController>(*user, pricing)) {
  component_ = buildRootComponent();
}

ftxui::Component UserPanel::buildRootComponent() {
  using namespace ftxui;
  idleForm_ = buildIdleForm();
  paymentForm_ = buildPaymentForm();
  auto ackButtons = buildAckButtons();
  btnEndSession_ = Button(
      "End Session", [this] { controller_->endSession(); },
      ButtonOption::Simple());

  auto layout = Container::Vertical(
      {idleForm_, paymentForm_, btnOk_, btnTimeoutOk_, btnEndSession_});

  return Renderer(layout, [this] {
    using namespace ftxui;
    Element main;
    const auto status = controller_->user().getStatus();
    if (status == UserStatus::IDLE)
      main = renderIdle();
    else if (status == UserStatus::WAITING_FOR_PAYMENT)
      main = renderPayment();
    else
      main = renderStatus();
    return vbox({main | flex, separator(),
                 btnEndSession_->Render() | color(Color::Red) | xflex});
  });
}

ftxui::Component UserPanel::buildIdleForm() {
  using namespace ftxui;
  auto inputFirst = Input(&controller_->firstNameMut(), "First name");
  auto inputLast = Input(&controller_->lastNameMut(), "Last name");
  auto radio = Radiobox(&controller_->ticketLabelsMut(),
                        &controller_->ticketTypeIndexMut());
  auto btnBuy = Button(
      "Proceed to payment", [this] { controller_->onBuy(); },
      ButtonOption::Simple());
  return Container::Vertical({inputFirst, inputLast, radio, btnBuy});
}

ftxui::Component UserPanel::buildPaymentForm() {
  using namespace ftxui;
  auto p500 = makeCoinButtons([c = controller_.get()] { c->removeCoin500(); },
                              [c = controller_.get()] { c->insertCoin500(); });
  auto p200 = makeCoinButtons([c = controller_.get()] { c->removeCoin200(); },
                              [c = controller_.get()] { c->insertCoin200(); });
  auto p100 = makeCoinButtons([c = controller_.get()] { c->removeCoin100(); },
                              [c = controller_.get()] { c->insertCoin100(); });
  auto p050 = makeCoinButtons([c = controller_.get()] { c->removeCoin050(); },
                              [c = controller_.get()] { c->insertCoin050(); });
  auto p010 = makeCoinButtons([c = controller_.get()] { c->removeCoin010(); },
                              [c = controller_.get()] { c->insertCoin010(); });
  auto btnPay = Button(
      "Confirm payment", [this] { controller_->onPay(); },
      ButtonOption::Simple());
  auto btnCancel = Button(
      "Cancel payment", [this] { controller_->onCancelPayment(); },
      ButtonOption::Simple());
  return Container::Vertical({p500, p200, p100, p050, p010, btnPay, btnCancel});
}

ftxui::Component UserPanel::buildAckButtons() {
  using namespace ftxui;
  btnOk_ = Button(
      "OK", [this] { controller_->onAcknowledge(); }, ButtonOption::Simple());
  btnTimeoutOk_ = Button(
      "OK", [this] { controller_->onTimeoutAcknowledge(); },
      ButtonOption::Simple());
  return Container::Vertical({btnOk_, btnTimeoutOk_});
}

ftxui::Element UserPanel::renderWallet() const {
  using namespace ftxui;
  const auto& w = controller_->wallet();
  return vbox({text("1. My wallet:") | bold, walletRow("5.0 zl:", w.n500),
               walletRow("2.0 zl:", w.n200), walletRow("1.0 zl:", w.n100),
               walletRow("0.5 zl:", w.n050), walletRow("0.1 zl:", w.n010)});
}

ftxui::Element UserPanel::renderPurchasedTickets() const {
  using namespace ftxui;
  Elements out;
  auto tickets = controller_->user().getTickets();
  if (tickets.empty()) return vbox(std::move(out));
  out.push_back(separator());
  out.push_back(text("--- PURCHASED TICKETS ---") | bold |
                color(Color::GreenLight) | center);
  for (const auto& t : tickets) {
    const auto typ = (t.type_ == TicketType::NORMAL) ? "Fare" : "Half-price";
    out.push_back(text(std::format("[{}] {} {} - {}", t.ticketID_, t.firstName_,
                                   t.lastName_, typ)) |
                  color(Color::Cyan));
  }
  return vbox(std::move(out));
}

ftxui::Element UserPanel::renderIdle() const {
  using namespace ftxui;
  return vbox({text(controller_->user().getUserID()) | bold, separator(),
               renderWallet(), separator(), text("2. Ticket info:") | bold,
               idleForm_->ChildAt(0)->Render(), idleForm_->ChildAt(1)->Render(),
               idleForm_->ChildAt(2)->Render(),
               text(controller_->errorMsg()) | color(Color::Red),
               idleForm_->ChildAt(3)->Render(), separator(),
               renderPurchasedTickets(), separator(),
               hbox({text("Session Time left: "),
                     text(std::to_string(controller_->user().secondLeft()) +
                          "s") |
                         color(Color::Yellow)})}) |
         border;
}

ftxui::Element UserPanel::renderPayment() const {
  using namespace ftxui;
  const double price = controller_->currentPrice();
  const double insertedTotal = controller_->inserted().total();
  const auto& ins = controller_->inserted();

  return vbox({
             text(controller_->user().getUserID()) | bold,
             separator(),
             text("--- PAYMENT ---") | bold | center,
             text("To pay: " + std::format("{:.2f} zl", price)) |
                 color(Color::Yellow),
             text("Thrown: " + std::format("{:.2f} zl", insertedTotal)) |
                 color(Color::Green),
             separator(),
             text("Select coins:"),
             coinRow("5.0 zl:", ins.n500, paymentForm_->ChildAt(0)),
             coinRow("2.0 zl:", ins.n200, paymentForm_->ChildAt(1)),
             coinRow("1.0 zl:", ins.n100, paymentForm_->ChildAt(2)),
             coinRow("0.5 zl:", ins.n050, paymentForm_->ChildAt(3)),
             coinRow("0.1 zl:", ins.n010, paymentForm_->ChildAt(4)),
             separator(),
             paymentForm_->ChildAt(5)->Render() | center,
             paymentForm_->ChildAt(6)->Render() | center | color(Color::Red),
             separator(),
             hbox({text("Payment Time left: "),
                   text(std::to_string(controller_->user().paymentTimeLeft()) +
                        "s") |
                       color(Color::RedLight)}) |
                 center,
         }) |
         border;
}

ftxui::Element UserPanel::withHeader(ftxui::Element content) const {
  using namespace ftxui;
  return vbox({text(controller_->user().getUserID()) | bold, separator(),
               std::move(content)}) |
         border;
}

ftxui::Element UserPanel::renderStatus() const {
  using namespace ftxui;
  const auto status = controller_->user().getStatus();
  const auto& info = infoFor(status);

  if (status == UserStatus::PAYMENT_TIMEOUT) {
    return withHeader(vbox({text(info.message) | color(info.color) | center,
                            separator(), btnTimeoutOk_->Render() | center}));
  }
  if (isAcknowledgeable(status)) {
    return withHeader(vbox({text(info.message) | color(info.color) | center,
                            separator(), btnOk_->Render() | center}));
  }
  return withHeader(text(info.message) | color(info.color));
}

const UserPanel::StatusInfo& UserPanel::infoFor(UserStatus status) {
  using namespace ftxui;
  static const std::unordered_map<UserStatus, StatusInfo> map = {
      {UserStatus::IDLE, {"...", Color::GrayLight}},
      {UserStatus::WAITING_FOR_TICKET,
       {"No tickets available. Waiting...", Color::Yellow}},
      {UserStatus::WAITING_FOR_PAYMENT, {"", Color::White}},
      {UserStatus::BUYING, {"Processing payment...", Color::Blue}},
      {UserStatus::DONE, {"SUCCESS! Ticket printed.", Color::Green}},
      {UserStatus::ERROR, {"Error - Transaction interrupted", Color::Red}},
      {UserStatus::PAYMENT_REJECTED,
       {"Rejected: No change / Amount mismatch", Color::Red}},
      {UserStatus::PAYMENT_TIMEOUT,
       {"Payment Time Out! Reservation cancelled.", Color::RedLight}},
      {UserStatus::EXPIRED, {"Session expired", Color::RedLight}}};
  return map.at(status);
}

}  // namespace ticket
