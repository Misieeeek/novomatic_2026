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
  auto btnAdd = Button(
      "+ New user",
      [this] {
        if (userMgr_.canAddUser()) userMgr_.addUser();
      },
      ButtonOption::Simple());

  auto bottom = Renderer([this] {
    userMgr_.cleanup();
    syncPanels();
    return buildBottomElement();
  });

  auto layout = Container::Vertical({btnAdd, bottom});

  return Renderer(layout, [this, btnAdd, bottom] {
    auto pool = TicketPool::instance().available();
    return vbox({
        hbox({
            text("Ticket Machine") | bold | flex,
            text("Tickets: " + std::to_string(pool)) | color(Color::Cyan),
            separator(),
            btnAdd->Render(),
        }),
        separator(),
        bottom->Render() | flex,
    });
  });
}

void TUIManager::syncPanels() {
  auto users = userMgr_.getUsers();
  std::erase_if(panels_, [&users](const std::unique_ptr<UserPanel>& p) {
    return std::none_of(users.begin(), users.end(), [&p](User* u) {
      return u->getUserID() == p->getUserID();
    });
  });

  for (User* user : users) {
    bool exists = std::any_of(panels_.begin(), panels_.end(),
                              [&user](const std::unique_ptr<UserPanel>& p) {
                                return p->getUserID() == user->getUserID();
                              });
    if (!exists) panels_.push_back(std::make_unique<UserPanel>(user));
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
    cols.push_back(panel->buildFormElement() | flex);

    if (&panel != &panels_.back()) {
      cols.push_back(separator());
    }
  }

  return hbox(std::move(cols));
}
}  // namespace ticket
