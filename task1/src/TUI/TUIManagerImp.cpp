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

  auto btnAdd = Button(
      "+ New user",
      [this] {
        if (!userMgr_.canAddUser()) return;
        userMgr_.addUser();
        syncPanels();
      },
      ButtonOption::Simple());

  auto empty = Renderer([] {
    return text("Press '+ New user' to start simulation") |
           color(Color::GrayDark) | center;
  });

  auto layout = Container::Vertical({btnAdd, panelContainer_});

  return Renderer(layout, [this, btnAdd] {
    using namespace ftxui;
    userMgr_.cleanup();
    removeStalePanels();

    auto pool = TicketPool::instance().available();

    Element bottom = panels_.empty()
                         ? (text("Press '+ New user' to start simulation") |
                            color(Color::GrayDark) | center)
                         : panelContainer_->Render();

    return vbox({
        hbox({
            text("Ticket Machine") | bold | flex,
            text("Number of tickets: " + std::to_string(pool)),
            separator(),
            btnAdd->Render(),
        }),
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
  std::erase_if(panels_, [&](const std::unique_ptr<UserPanel>& p) {
    bool gone = std::none_of(users.begin(), users.end(), [&](User* u) {
      return u->getUserID() == p->getUserID();
    });
    if (gone) {
      p->getComponent()->Detach();
    }
    return gone;
  });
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
