
#include <gtest/gtest.h>

#include <chrono>

import Logger.FilterCriteria;
import Logger.FilterFactory;
import Logger.LogEntry;
import Logger.LogLevel;

using namespace logg;

namespace {
LogEntry::TimePoint makeTime(int y, unsigned m, unsigned d, int h = 0,
                             int min = 0, int s = 0) {
  std::tm tm{};
  tm.tm_year = y - 1900;
  tm.tm_mon = static_cast<int>(m) - 1;
  tm.tm_mday = static_cast<int>(d);
  tm.tm_hour = h;
  tm.tm_min = min;
  tm.tm_sec = s;
  tm.tm_isdst = -1;
  return std::chrono::system_clock::from_time_t(std::mktime(&tm));
}
}  // namespace

TEST(FilterFactoryTest, EmptyCriteriaProducesMatchAll) {
  FilterCriteria c;
  FilterFactory ff;
  auto f = ff.createFrom(c);
  ASSERT_NE(f, nullptr);
  LogEntry e{makeTime(2026, 1, 1), LogLevel::INFO, "S", "M"};
  EXPECT_TRUE(f->matches(e));
}

TEST(FilterFactoryTest, CombinesAllCriteriaWithAnd) {
  FilterCriteria c;
  c.levels = {LogLevel::ERROR};
  c.sources = {"Steam"};
  c.messagePattern = "fail";
  FilterFactory ff;
  auto f = ff.createFrom(c);

  LogEntry match{makeTime(2026, 1, 1), LogLevel::ERROR, "Steam", "fail!"};
  LogEntry wrongLevel{makeTime(2026, 1, 1), LogLevel::INFO, "Steam", "fail!"};
  LogEntry wrongSource{makeTime(2026, 1, 1), LogLevel::ERROR, "GOG", "fail!"};
  LogEntry wrongMsg{makeTime(2026, 1, 1), LogLevel::ERROR, "Steam", "ok"};

  EXPECT_TRUE(f->matches(match));
  EXPECT_FALSE(f->matches(wrongLevel));
  EXPECT_FALSE(f->matches(wrongSource));
  EXPECT_FALSE(f->matches(wrongMsg));
}

TEST(FilterFactoryTest, AnyMatchCombinesWithOr) {
  FilterCriteria c;
  c.levels = {LogLevel::ERROR};
  c.sources = {"Steam"};
  c.anyMatch = true;
  FilterFactory ff;
  auto f = ff.createFrom(c);

  LogEntry justLevel{makeTime(2026, 1, 1), LogLevel::ERROR, "GOG", "m"};
  LogEntry justSource{makeTime(2026, 1, 1), LogLevel::INFO, "Steam", "m"};
  LogEntry neither{makeTime(2026, 1, 1), LogLevel::INFO, "GOG", "m"};

  EXPECT_TRUE(f->matches(justLevel));
  EXPECT_TRUE(f->matches(justSource));
  EXPECT_FALSE(f->matches(neither));
}

TEST(FilterFactoryTest, InvertFlagNegatesResult) {
  FilterCriteria c;
  c.levels = {LogLevel::ERROR};
  c.invertMatch = true;
  FilterFactory ff;
  auto f = ff.createFrom(c);

  LogEntry err{makeTime(2026, 1, 1), LogLevel::ERROR, "S", "M"};
  LogEntry info{makeTime(2026, 1, 1), LogLevel::INFO, "S", "M"};

  EXPECT_FALSE(f->matches(err));
  EXPECT_TRUE(f->matches(info));
}

TEST(FilterFactoryTest, TimeRangeApplied) {
  FilterCriteria c;
  c.timeFrom = makeTime(2026, 1, 25, 14, 0, 0);
  c.timeTo = makeTime(2026, 1, 25, 16, 0, 0);
  FilterFactory ff;
  auto f = ff.createFrom(c);

  LogEntry inside{makeTime(2026, 1, 25, 15, 0, 0), LogLevel::INFO, "S", "M"};
  LogEntry outside{makeTime(2026, 1, 25, 13, 0, 0), LogLevel::INFO, "S", "M"};

  EXPECT_TRUE(f->matches(inside));
  EXPECT_FALSE(f->matches(outside));
}
