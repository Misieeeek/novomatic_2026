#include <gtest/gtest.h>

import TicketMachine.Ticket;

using namespace ticket;

TEST(Denominations, EmptyByDefault) {
  Denominations d;
  EXPECT_TRUE(d.isEmpty());
  EXPECT_EQ(d.totalCents(), 0);
  EXPECT_DOUBLE_EQ(d.total(), 0.0);
}

TEST(Denominations, TotalCentsArithmetic) {
  Denominations d{1, 2, 3, 4, 5};
  EXPECT_EQ(d.totalCents(), 1450);
  EXPECT_DOUBLE_EQ(d.total(), 14.50);
}

TEST(Denominations, PlusAssignAccumulates) {
  Denominations a{1, 0, 1, 0, 0};
  Denominations b{0, 1, 0, 1, 0};
  a += b;
  EXPECT_EQ(a, (Denominations{1, 1, 1, 1, 0}));
}

TEST(Denominations, MinusAssignSubtracts) {
  Denominations a{2, 2, 2, 2, 2};
  Denominations b{1, 1, 1, 1, 1};
  a -= b;
  EXPECT_EQ(a, (Denominations{1, 1, 1, 1, 1}));
}

TEST(Denominations, BinaryPlusReturnsSum) {
  Denominations a{1, 0, 0, 0, 0};
  Denominations b{0, 1, 0, 0, 0};
  auto c = a + b;
  EXPECT_EQ(c, (Denominations{1, 1, 0, 0, 0}));
  EXPECT_EQ(a, (Denominations{1, 0, 0, 0, 0}));
}

TEST(Denominations, EqualityByValue) {
  EXPECT_EQ((Denominations{1, 2, 3, 4, 5}), (Denominations{1, 2, 3, 4, 5}));
  EXPECT_NE((Denominations{1, 2, 3, 4, 5}), (Denominations{5, 4, 3, 2, 1}));
}
