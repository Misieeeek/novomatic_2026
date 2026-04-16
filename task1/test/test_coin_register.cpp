#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mocks.hpp"

import TicketMachine.CoinRegister;
import TicketMachine.ChangeCalculator;
import TicketMachine.Ticket;

using namespace ticket;
using namespace ticket::test;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgReferee;

TEST(CoinRegister, SettleFailsWhenInsertedLessThanPrice) {
  GreedyChangeCalculator calc;
  CoinRegister reg(calc);
  Denominations out;
  EXPECT_FALSE(reg.settle(500, Denominations{0, 1, 0, 0, 0}, out));
}

TEST(CoinRegister, SettleSucceedsWithExactAmount) {
  GreedyChangeCalculator calc;
  CoinRegister reg(calc, {0, 0, 0, 0, 0});
  Denominations out;
  EXPECT_TRUE(reg.settle(500, Denominations{1, 0, 0, 0, 0}, out));
  EXPECT_TRUE(out.isEmpty());
  EXPECT_EQ(reg.snapshot(), (Denominations{1, 0, 0, 0, 0}));
}

TEST(CoinRegister, SettleGivesCorrectChange) {
  GreedyChangeCalculator calc;
  CoinRegister reg(calc, {0, 0, 5, 5, 0});

  Denominations out;

  EXPECT_TRUE(reg.settle(250, Denominations{1, 0, 0, 0, 0}, out));

  EXPECT_EQ(out.n200, 0);
  EXPECT_EQ(out.n100, 2);
  EXPECT_EQ(out.n050, 1);
  EXPECT_EQ(out.n010, 0);
}

TEST(CoinRegister, StateUnchangedWhenChangeImpossible) {
  GreedyChangeCalculator calc;
  Denominations initial{0, 0, 0, 0, 0};
  CoinRegister reg(calc, initial);
  Denominations out;
  EXPECT_FALSE(reg.settle(250, Denominations{1, 0, 0, 0, 0}, out));
  EXPECT_EQ(reg.snapshot(), initial);
}

TEST(CoinRegister, GivesChangeUsingInsertedCoins) {
  GreedyChangeCalculator calc;
  CoinRegister reg(calc, {0, 0, 0, 1, 0});
  Denominations out;
  EXPECT_TRUE(reg.settle(250, Denominations{0, 1, 1, 0, 0}, out));
  EXPECT_EQ(out, (Denominations{0, 0, 0, 1, 0}));
  EXPECT_EQ(reg.snapshot(), (Denominations{0, 1, 1, 0, 0}));
}

TEST(CoinRegister, DelegatesToCalculator) {
  MockChangeCalculator mockCalc;
  EXPECT_CALL(mockCalc, tryCompute(250, _, _))
      .WillOnce(
          DoAll(SetArgReferee<2>(Denominations{0, 0, 0, 0, 25}), Return(true)));
  CoinRegister reg(mockCalc, {0, 0, 0, 0, 100});
  Denominations out;
  EXPECT_TRUE(reg.settle(250, Denominations{1, 0, 0, 0, 0}, out));
  EXPECT_EQ(out.n010, 25);
}
