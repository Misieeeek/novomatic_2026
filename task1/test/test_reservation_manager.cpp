#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mocks.hpp"

import TicketMachine.ReservationManager;
import TicketMachine.Order;
import TicketMachine.Ticket;

using namespace ticket;
using namespace ticket::test;
using ::testing::_;
using ::testing::Return;

class ReservationTest : public ::testing::Test {
 protected:
  MockTicketPool pool;
  MockTicketFactory factory;
  TicketOrder sampleOrder{"John", "Smith", TicketType::NORMAL};
};

TEST_F(ReservationTest, ReserveSucceedsWhenPoolHasTickets) {
  EXPECT_CALL(pool, take()).WillOnce(Return(true));
  ReservationManager mgr(pool, factory);
  EXPECT_TRUE(mgr.tryReserve("U-1", sampleOrder));
}

TEST_F(ReservationTest, ReserveFailsWhenPoolEmpty) {
  EXPECT_CALL(pool, take()).WillOnce(Return(false));
  ReservationManager mgr(pool, factory);
  EXPECT_FALSE(mgr.tryReserve("U-1", sampleOrder));
}

TEST_F(ReservationTest, ReserveFailsOnDuplicateUser) {
  EXPECT_CALL(pool, take()).WillOnce(Return(true));
  ReservationManager mgr(pool, factory);
  EXPECT_TRUE(mgr.tryReserve("U-1", sampleOrder));
  EXPECT_FALSE(mgr.tryReserve("U-1", sampleOrder));
}

TEST_F(ReservationTest, CommitProducesTicketAndClearsPending) {
  EXPECT_CALL(pool, take()).WillOnce(Return(true));
  Ticket expected{.ticketID_ = "S-1",
                  .firstName_ = "John",
                  .lastName_ = "Smith",
                  .type_ = TicketType::NORMAL};
  EXPECT_CALL(factory, create(_)).WillOnce(Return(expected));
  ReservationManager mgr(pool, factory);
  mgr.tryReserve("U-1", sampleOrder);
  auto ticket = mgr.commit("U-1");
  ASSERT_TRUE(ticket.has_value());
  EXPECT_EQ(ticket->ticketID_, "S-1");
  EXPECT_FALSE(mgr.isBusy());
}

TEST_F(ReservationTest, CommitWithoutReserveReturnsNullopt) {
  ReservationManager mgr(pool, factory);
  EXPECT_FALSE(mgr.commit("U-missing").has_value());
}

TEST_F(ReservationTest, ReleaseReturnsTicketToPool) {
  EXPECT_CALL(pool, take()).WillOnce(Return(true));
  EXPECT_CALL(pool, release()).Times(1);
  ReservationManager mgr(pool, factory);
  mgr.tryReserve("U-1", sampleOrder);
  mgr.release("U-1");
  EXPECT_FALSE(mgr.isBusy());
}

TEST_F(ReservationTest, ReleaseOfUnknownUserDoesNothing) {
  EXPECT_CALL(pool, release()).Times(0);
  ReservationManager mgr(pool, factory);
  mgr.release("U-nonexistent");
}
