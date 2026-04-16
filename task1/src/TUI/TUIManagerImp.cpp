module;

#include <algorithm>
#include <chrono>
#include <format>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <memory>
#include <string>
#include <thread>

module TicketMachine.TUIManager;

import TicketMachine.UserManager;
import TicketMachine.UserFsm;
import TicketMachine.User;
import TicketMachine.Panel;
import TicketMachine.Ticket;

namespace ticket {

void TUIManager::run() {
  auto root = buildRoot();
  std::jthread refresher([this](std::stop_token st) { startRefresher(st); });
  screen_.Loop(root);
}

void TUIManager::startRefresher(std::stop_token st) {
  while (!st.stop_requested()) {
    std::this_thread::sleep_for(timing_.tuiRefreshInterval);
    screen_.PostEvent(ftxui::Event::Custom);
  }
}

ftxui::Component TUIManager::buildHeaderButtons() {
  using namespace ftxui;
  btnQuit_ = Button("Quit", screen_.ExitLoopClosure(), ButtonOption::Simple());
  btnAdd_ = Button(
      "+ New user",
      [this] {
        if (!userMgr_.canAddUser()) {
          showWarning_ = true;
          warningUntil_ =
              std::chrono::steady_clock::now() + timing_.warningDisplayDuration;
          screen_.PostEvent(ftxui::Event::Custom);
          return;
        }
        userMgr_.addUser();
        syncPanels();
      },
      ButtonOption::Simple());
  return Container::Horizontal({btnQuit_, btnAdd_});
}

ftxui::Component TUIManager::buildRoot() {
  using namespace ftxui;
  panelContainer_ = Container::Horizontal({});
  auto headerButtons = buildHeaderButtons();
  auto layout = Container::Vertical({headerButtons, panelContainer_});

  layout |= CatchEvent([this](Event e) {
    if (e != Event::Custom) return false;
    removeStalePanels();
    userMgr_.cleanup();
    if (showWarning_ && std::chrono::steady_clock::now() > warningUntil_)
      showWarning_ = false;
    return true;
  });

  return Renderer(layout, [this] {
    using namespace ftxui;
    auto snap = coins_.snapshot();
    return vbox({
        buildHeaderRow(),
        separator(),
        text(std::format("Cash register: 5zl({}) 2zl({}) 1zl({}) 0.5zl({}) "
                         "0.1zl({})",
                         snap.n500, snap.n200, snap.n100, snap.n050,
                         snap.n010)) |
            center | color(Color::Cyan),
        separator(),
        buildBottomElement() | flex,
    });
  });
}

ftxui::Element TUIManager::buildHeaderRow() const {
  using namespace ftxui;
  Element warning = showWarning_ ? text(" (Max limit reached!)") |
                                       color(Color::RedLight) | bold
                                 : text("");
  return hbox({
      btnQuit_->Render(),
      separator(),
      text("Ticket Machine") | bold | flex | center,
      separator(),
      text("Tickets: " + std::to_string(pool_.available())),
      separator(),
      hbox({btnAdd_->Render(), warning}),
  });
}

ftxui::Element TUIManager::buildBottomElement() const {
  using namespace ftxui;
  if (panels_.empty()) {
    return text("Press '+ New user' to start") | color(Color::GrayDark) |
           center;
  }
  Elements cols;
  for (std::size_t i = 0; i < panels_.size(); ++i) {
    cols.push_back(panels_[i]->getComponent()->Render() | flex);
    if (i + 1 < panels_.size()) cols.push_back(separator());
  }
  return hbox(std::move(cols));
}

void TUIManager::syncPanels() {
  auto users = userMgr_.getUsers();
  for (User* user : users) {
    const bool exists =
        std::any_of(panels_.begin(), panels_.end(),
                    [&](const std::unique_ptr<UserPanel>& p) {
                      return p->getUserID() == user->getUserID();
                    });
    if (!exists) {
      auto& panel =
          panels_.emplace_back(std::make_unique<UserPanel>(user, pricing_));
      panelContainer_->Add(panel->getComponent());
    }
  }
}

void TUIManager::removeStalePanels() {
  auto users = userMgr_.getUsers();
  bool changed = false;
  std::erase_if(panels_, [&](const std::unique_ptr<UserPanel>& p) {
    auto it = std::find_if(users.begin(), users.end(), [&](User* u) {
      return u->getUserID() == p->getUserID();
    });
    const bool gone =
        (it == users.end()) || ((*it)->getStatus() == UserStatus::EXPIRED);
    if (gone) changed = true;
    return gone;
  });
  if (!changed) return;
  panelContainer_->DetachAllChildren();
  for (auto& p : panels_) panelContainer_->Add(p->getComponent());
}

}  // namespace ticket
