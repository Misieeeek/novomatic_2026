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
import TicketMachine.CoinRegister;
import TicketMachine.Pricing;
import TicketMachine.Common;

export namespace ticket {

class TUIManager {
 public:
  TUIManager(UserManager& userMgr, ITicketPool& pool, ICoinRegister& coins,
             IPricingStrategy& pricing, TimingConfig timing = {})
      : userMgr_(userMgr),
        pool_(pool),
        coins_(coins),
        pricing_(pricing),
        timing_(timing) {}

  void run();

 private:
  ftxui::Component buildRoot();
  ftxui::Component buildHeaderButtons();
  ftxui::Element buildHeaderRow() const;
  ftxui::Element buildBottomElement() const;
  void syncPanels();
  void removeStalePanels();
  void startRefresher(std::stop_token st);

  UserManager& userMgr_;
  ITicketPool& pool_;
  ICoinRegister& coins_;
  IPricingStrategy& pricing_;
  TimingConfig timing_;

  ftxui::Component panelContainer_;
  std::vector<std::unique_ptr<UserPanel>> panels_;
  ftxui::ScreenInteractive screen_ = ftxui::ScreenInteractive::Fullscreen();

  bool showWarning_ = false;
  std::chrono::steady_clock::time_point warningUntil_{};

  ftxui::Component btnQuit_;
  ftxui::Component btnAdd_;
};

}  // namespace ticket
