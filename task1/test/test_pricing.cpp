#include <gtest/gtest.h>

import TicketMachine.Pricing;
import TicketMachine.Ticket;

using namespace ticket;

TEST(Pricing, NormalIsFiveZloty) {
  StandardPricing p;
  EXPECT_EQ(p.priceCentsFor(TicketType::NORMAL), 500);
  EXPECT_DOUBLE_EQ(p.priceFor(TicketType::NORMAL), 5.00);
}

TEST(Pricing, DiscountIsTwoFifty) {
  StandardPricing p;
  EXPECT_EQ(p.priceCentsFor(TicketType::DISCOUNT), 250);
  EXPECT_DOUBLE_EQ(p.priceFor(TicketType::DISCOUNT), 2.50);
}
