#include <gtest/gtest.h>

#include <chrono>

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
  auto t = std::mktime(&tm);
  return std::chrono::system_clock::from_time_t(t);
}
}  // namespace

TEST(LogEntryTest, DefaultConstruction) {
  LogEntry e;
  EXPECT_EQ(e.level(), LogLevel::UNKNOWN);
  EXPECT_TRUE(e.source().empty());
  EXPECT_TRUE(e.message().empty());
}

TEST(LogEntryTest, ParameterizedConstruction) {
  auto ts = makeTime(2026, 1, 25, 15, 0, 0);
  LogEntry e{ts, LogLevel::ERROR, "Steam", "Cyberpunky"};
  EXPECT_EQ(e.timestamp(), ts);
  EXPECT_EQ(e.level(), LogLevel::ERROR);
  EXPECT_EQ(e.source(), "Steam");
  EXPECT_EQ(e.message(), "Cyberpunky");
}

TEST(LogEntryTest, Equality) {
  auto ts = makeTime(2026, 1, 25);
  LogEntry a{ts, LogLevel::INFO, "Src", "Msg"};
  LogEntry b{ts, LogLevel::INFO, "Src", "Msg"};
  LogEntry c{ts, LogLevel::WARN, "Src", "Msg"};
  EXPECT_EQ(a, b);
  EXPECT_FALSE(a == c);
}

TEST(LogEntryTest, ToStringContainsAllFields) {
  auto ts = makeTime(2026, 1, 25, 15, 0, 0);
  LogEntry e{ts, LogLevel::ERROR, "Steam", "Cyberpunky"};
  auto s = e.toString();
  EXPECT_NE(s.find("ERROR"), std::string::npos);
  EXPECT_NE(s.find("Steam"), std::string::npos);
  EXPECT_NE(s.find("Cyberpunky"), std::string::npos);
  EXPECT_NE(s.find("2026"), std::string::npos);
}
