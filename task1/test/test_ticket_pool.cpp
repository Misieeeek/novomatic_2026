#include <gtest/gtest.h>

#include <atomic>
#include <thread>
#include <vector>

import TicketMachine.Pool;

using namespace ticket;

TEST(TicketPool, InitialCount) {
  TicketPool p(5);
  EXPECT_EQ(p.available(), 5);
}

TEST(TicketPool, TakeDecrements) {
  TicketPool p(2);
  EXPECT_TRUE(p.take());
  EXPECT_EQ(p.available(), 1);
  EXPECT_TRUE(p.take());
  EXPECT_EQ(p.available(), 0);
  EXPECT_FALSE(p.take());
}

TEST(TicketPool, ReleaseIncrements) {
  TicketPool p(0);
  p.release();
  EXPECT_EQ(p.available(), 1);
  EXPECT_TRUE(p.take());
}

TEST(TicketPool, ConcurrentTakeNoOverflow) {
  constexpr int N = 100;
  TicketPool p(N);
  std::atomic<int> successes{0};
  std::vector<std::jthread> threads;
  for (int i = 0; i < N * 2; ++i) {
    threads.emplace_back([&] {
      if (p.take()) ++successes;
    });
  }
  threads.clear();
  EXPECT_EQ(successes.load(), N);
  EXPECT_EQ(p.available(), 0);
}
