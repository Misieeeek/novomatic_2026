#include <gtest/gtest.h>

#include "mocks.hpp"

import TicketMachine.UserManager;
import TicketMachine.User;
import TicketMachine.Common;

using namespace ticket;
using namespace ticket::test;

TEST(UserManager, CannotAddBeyondMax) {
  SequentialIDGenerator idGen;
  GreedyChangeCalculator calc;
  TicketPool pool(10);
  CoinRegister reg(calc);
  MockTicketFactory factory;
  StandardPricing pricing;
  SteadyClock clock;
  ReservationManager resMgr(pool, factory);

  UserManager mgr(idGen, [&] {
    return UserDeps{resMgr, reg, pricing, clock, TimingConfig{}};
  });

  EXPECT_TRUE(mgr.canAddUser());
  EXPECT_TRUE(mgr.addUser());
  EXPECT_TRUE(mgr.addUser());
  EXPECT_TRUE(mgr.addUser());
  EXPECT_FALSE(mgr.canAddUser());
  EXPECT_FALSE(mgr.addUser());

  mgr.stopAll();
}
