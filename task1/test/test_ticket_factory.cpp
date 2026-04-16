#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mocks.hpp"

import TicketMachine.TicketFactory;
import TicketMachine.Order;

using namespace ticket;
using namespace ticket::test;
using ::testing::Return;

TEST(TicketFactory, CreatesTicketWithGeneratedID) {
  MockIDGenerator idGen;
  EXPECT_CALL(idGen, generate("S-")).WillOnce(Return("S-42"));
  TicketFactory factory(idGen);
  TicketOrder order("Anna", "Kowalska", TicketType::DISCOUNT);
  auto t = factory.create(order);
  EXPECT_EQ(t.ticketID_, "S-42");
  EXPECT_EQ(t.firstName_, "Anna");
  EXPECT_EQ(t.lastName_, "Kowalska");
  EXPECT_EQ(t.type_, TicketType::DISCOUNT);
}

TEST(TicketFactory, CustomPrefix) {
  MockIDGenerator idGen;
  EXPECT_CALL(idGen, generate("X-")).WillOnce(Return("X-1"));
  TicketFactory factory(idGen, "X-");
  auto t = factory.create(TicketOrder("A", "B", TicketType::NORMAL));
  EXPECT_EQ(t.ticketID_, "X-1");
}
