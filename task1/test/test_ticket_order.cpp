#include <gtest/gtest.h>

import TicketMachine.Order;
import TicketMachine.Ticket;

using namespace ticket;

TEST(TicketOrder, EmptyNameInvalid) {
  EXPECT_FALSE(TicketOrder("", "Smith", TicketType::NORMAL).isValid());
  EXPECT_FALSE(TicketOrder("John", "", TicketType::NORMAL).isValid());
  EXPECT_FALSE(TicketOrder("", "", TicketType::NORMAL).isValid());
}

TEST(TicketOrder, FullNameValid) {
  EXPECT_TRUE(TicketOrder("John", "Smith", TicketType::NORMAL).isValid());
}

TEST(TicketOrder, Summary) {
  TicketOrder o("Anna", "Nowak", TicketType::DISCOUNT);
  EXPECT_NE(o.summary().find("Anna Nowak"), std::string::npos);
  EXPECT_NE(o.summary().find("half-price"), std::string::npos);
}
