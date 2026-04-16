module;

#include <chrono>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>
#include <thread>

module TicketMachine.TUIManager;

import TicketMachine.User;
import TicketMachine.UserManager;
import TicketMachine.Pool;
import TicketMachine.Common;

namespace ticket {
void TUIManager::run() {
  auto root = buildRoot();

  std::jthread refresher([this](std::stop_token st) {
    while (!st.stop_requested()) {
      std::this_thread::sleep_for(std::chrono::seconds(1));
      screen_.PostEvent(ftxui::Event::Custom);
    }
  });

  screen_.Loop(root);
}

ftxui::Component TUIManager::buildRoot() {
  using namespace ftxui;
  panelContainer_ = Container::Horizontal({});

  auto showWarning = std::make_shared<bool>(false);
  auto lastWarningTime =
      std::make_shared<std::chrono::steady_clock::time_point>();

  auto btnQuit =
      Button("Quit", screen_.ExitLoopClosure(), ButtonOption::Simple());

  auto btnAdd = Button(
      "+ New user",
      [this, showWarning, lastWarningTime] {
        if (!userMgr_.canAddUser()) {
          *showWarning = true;
          *lastWarningTime = std::chrono::steady_clock::now();
          screen_.PostEvent(ftxui::Event::Custom);
          return;
        }
        userMgr_.addUser();
        syncPanels();
      },
      ButtonOption::Simple());

  auto buttonsLayout = Container::Horizontal({btnQuit, btnAdd});
  auto layout = Container::Vertical({buttonsLayout, panelContainer_});

  layout |= CatchEvent([this, showWarning, lastWarningTime](Event e) {
    if (e == Event::Custom) {
      removeStalePanels();
      userMgr_.cleanup();

      if (*showWarning && (std::chrono::steady_clock::now() - *lastWarningTime >
                           std::chrono::seconds(5))) {
        *showWarning = false;
      }
      return true;
    }
    return false;
  });

  return Renderer(layout, [this, btnQuit, btnAdd, showWarning] {
    using namespace ftxui;
    auto pool = TicketPool::instance().available();
    auto coins = TicketPool::instance().getCoins();

    Element bottom = buildBottomElement();

    Element limitWarning = *showWarning ? text(" (Max limit reached!)") |
                                              color(Color::RedLight) | bold
                                        : text("");

    std::string coinStr = std::format(
        "Cash register: 5zl({}) 2zl({}) 1zl({}) 0.5zl({}) 0.1zl({})",
        coins.n500, coins.n200, coins.n100, coins.n050, coins.n010);

    return vbox({
        hbox({
            btnQuit->Render(),
            separator(),
            text("Ticket Machine") | bold | flex | center,
            separator(),
            text("Tickets: " + std::to_string(pool)),
            separator(),
            hbox({btnAdd->Render(), limitWarning}),
        }),
        separator(),
        text(coinStr) | center | color(Color::Cyan),
        separator(),
        bottom | flex,
    });
  });
}

void TUIManager::syncPanels() {
  auto users = userMgr_.getUsers();
  for (User* user : users) {
    bool exists = std::any_of(panels_.begin(), panels_.end(),
                              [&](const std::unique_ptr<UserPanel>& p) {
                                return p->getUserID() == user->getUserID();
                              });
    if (!exists) {
      auto& panel = panels_.emplace_back(std::make_unique<UserPanel>(user));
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

    bool gone = false;
    if (it == users.end()) {
      gone = true;
    } else {
      auto status = (*it)->getStatus();
      if (status == UserStatus::EXPIRED) {
        gone = true;
      }
    }

    if (gone) changed = true;
    return gone;
  });

  if (changed) {
    panelContainer_->DetachAllChildren();
    for (auto& p : panels_) {
      panelContainer_->Add(p->getComponent());
    }
  }
}

ftxui::Element TUIManager::buildBottomElement() {
  using namespace ftxui;

  if (panels_.empty()) {
    return text("Press '+ New user' to start") | color(Color::GrayDark) |
           center;
  }

  Elements cols;
  for (auto& panel : panels_) {
    cols.push_back(panel->getComponent()->Render() | flex);

    if (&panel != &panels_.back()) {
      cols.push_back(separator());
    }
  }

  return hbox(std::move(cols));
}
}  // namespace ticket
