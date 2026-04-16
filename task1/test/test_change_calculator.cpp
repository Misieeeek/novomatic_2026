#include <gtest/gtest.h>

import TicketMachine.Ticket;
import TicketMachine.ChangeCalculator;

using namespace ticket;

class ChangeCalcTest : public ::testing::Test {
 protected:
  GreedyChangeCalculator calc;
};

TEST_F(ChangeCalcTest, ZeroChangeAlwaysSucceedsWithNothing) {
  Denominations available{10, 10, 10, 10, 10};
  Denominations out{99, 99, 99, 99, 99};
  EXPECT_TRUE(calc.tryCompute(0, available, out));
  EXPECT_TRUE(out.isEmpty());
}

TEST_F(ChangeCalcTest, ExactCoinAvailable) {
  Denominations available{1, 0, 0, 0, 0};
  Denominations out;
  EXPECT_TRUE(calc.tryCompute(500, available, out));
  EXPECT_EQ(out, (Denominations{1, 0, 0, 0, 0}));
}

TEST_F(ChangeCalcTest, GreedyPreferLargerDenominations) {
  Denominations available{10, 10, 10, 10, 10};
  Denominations out;
  EXPECT_TRUE(calc.tryCompute(750, available, out));
  EXPECT_EQ(out.n500, 1);
  EXPECT_EQ(out.n200, 1);
  EXPECT_EQ(out.n050, 1);
}

TEST_F(ChangeCalcTest, FailsWhenCannotMakeExactAmount) {
  Denominations available{0, 0, 0, 0, 1};
  Denominations out;
  EXPECT_FALSE(calc.tryCompute(50, available, out));
}

TEST_F(ChangeCalcTest, FailsWithEmptyAvailable) {
  Denominations available{};
  Denominations out;
  EXPECT_FALSE(calc.tryCompute(100, available, out));
}

TEST_F(ChangeCalcTest, UsesSmallerCoinsWhenLargerExhausted) {
  Denominations available{0, 0, 5, 0, 0};
  Denominations out;
  EXPECT_TRUE(calc.tryCompute(500, available, out));
  EXPECT_EQ(out.n100, 5);
}

TEST_F(ChangeCalcTest, GreedyNotOptimalCase) {
  Denominations available{0, 0, 0, 0, 4};
  Denominations out;
  EXPECT_TRUE(calc.tryCompute(40, available, out));
  EXPECT_EQ(out.n010, 4);
}
