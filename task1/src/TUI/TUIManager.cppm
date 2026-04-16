module;

#include <ftxui/component/component.hpp>
#include <ftxui/component/component_base.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <memory>
#include <vector>

export module TicketMachine.TUIManager;

import TicketMachine.UserManager;
import TicketMachine.Panel;
import TicketMachine.Pool;

export namespace ticket {
class TUIManager {
 public:
  explicit TUIManager(UserManager& userMgr) : userMgr_(userMgr) {}

  void run();

 private:
  ftxui::Component buildRoot();
  ftxui::Element buildBottomElement();
  void syncPanels();
  void removeStalePanels();

  ftxui::Component panelContainer_;
  UserManager& userMgr_;
  std::vector<std::unique_ptr<UserPanel>> panels_;
  ftxui::ScreenInteractive screen_ = ftxui::ScreenInteractive::Fullscreen();
};
}  // namespace ticket
