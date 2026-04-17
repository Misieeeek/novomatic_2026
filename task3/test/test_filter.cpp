
#include <gtest/gtest.h>

#include <chrono>
#include <memory>
#include <unordered_set>

import Logger.LevelFilter;
import Logger.SourceFilter;
import Logger.MessageFilter;
import Logger.TimeRangeFilter;
import Logger.CompositeFilter;
import Logger.FilterCriteria;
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

LogEntry makeEntry(LogLevel lv = LogLevel::INFO, std::string src = "Steam",
                   std::string msg = "Hello",
                   LogEntry::TimePoint ts = makeTime(2026, 1, 25)) {
  return LogEntry{ts, lv, std::move(src), std::move(msg)};
}
}  // namespace

TEST(LevelFilterTest, AcceptsMatchingLevel) {
  LevelFilter f{{LogLevel::ERROR, LogLevel::WARN}};
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::ERROR)));
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::WARN)));
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::INFO)));
}

TEST(LevelFilterTest, EmptySetAcceptsNothing) {
  LevelFilter f{{}};
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::INFO)));
}

TEST(SourceFilterTest, CaseInsensitiveByDefault) {
  SourceFilter f{{"steam", "gog"}, false};
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::INFO, "Steam")));
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::INFO, "GOG")));
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::INFO, "EPIC")));
}

TEST(SourceFilterTest, CaseSensitiveWhenRequested) {
  SourceFilter f{{"Steam"}, true};
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::INFO, "Steam")));
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::INFO, "steam")));
}

TEST(MessageFilterTest, SubstringCaseInsensitive) {
  MessageFilter f{{.pattern = "witcher", .caseSensitive = false}};
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::WARN, "GOG", "Witcher 4")));
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::WARN, "GOG", "WITCHER 4")));
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::WARN, "GOG", "Cyberpunk")));
}

TEST(MessageFilterTest, SubstringCaseSensitive) {
  MessageFilter f{{.pattern = "Witcher", .caseSensitive = true}};
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::WARN, "GOG", "Witcher 4")));
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::WARN, "GOG", "witcher 4")));
}

TEST(MessageFilterTest, RegexMatching) {
  MessageFilter f{
      {.pattern = "Witcher\\s+\\d+", .caseSensitive = false, .useRegex = true}};
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::WARN, "GOG", "Witcher 4")));
  EXPECT_TRUE(
      f.matches(makeEntry(LogLevel::WARN, "GOG", "the Witcher 3 arrives")));
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::WARN, "GOG", "Witcher Saga")));
}

TEST(MessageFilterTest, WholeWordMatching) {
  MessageFilter f{{.pattern = "game",
                   .caseSensitive = false,
                   .useRegex = false,
                   .wholeWord = true}};
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::INFO, "EPIC", "free game today")));
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::INFO, "EPIC", "gameplay update")));
}

TEST(TimeRangeFilterTest, IncludesInsideRange) {
  TimeRangeFilter f{makeTime(2026, 1, 25, 14, 0, 0),
                    makeTime(2026, 1, 25, 16, 0, 0)};
  EXPECT_TRUE(f.matches(
      makeEntry(LogLevel::INFO, "S", "M", makeTime(2026, 1, 25, 15, 0, 0))));
  EXPECT_FALSE(f.matches(
      makeEntry(LogLevel::INFO, "S", "M", makeTime(2026, 1, 25, 13, 0, 0))));
  EXPECT_FALSE(f.matches(
      makeEntry(LogLevel::INFO, "S", "M", makeTime(2026, 1, 25, 17, 0, 0))));
}

TEST(TimeRangeFilterTest, OpenFromEnd) {
  TimeRangeFilter f{makeTime(2026, 1, 25), std::nullopt};
  EXPECT_TRUE(
      f.matches(makeEntry(LogLevel::INFO, "S", "M", makeTime(2030, 1, 1))));
  EXPECT_FALSE(
      f.matches(makeEntry(LogLevel::INFO, "S", "M", makeTime(2020, 1, 1))));
}

TEST(TimeRangeFilterTest, OpenFromStart) {
  TimeRangeFilter f{std::nullopt, makeTime(2026, 1, 25)};
  EXPECT_TRUE(
      f.matches(makeEntry(LogLevel::INFO, "S", "M", makeTime(2020, 1, 1))));
  EXPECT_FALSE(
      f.matches(makeEntry(LogLevel::INFO, "S", "M", makeTime(2030, 1, 1))));
}

TEST(TimeRangeFilterTest, NoBoundsAcceptsAll) {
  TimeRangeFilter f{std::nullopt, std::nullopt};
  EXPECT_TRUE(f.matches(makeEntry()));
}

TEST(CompositeFilterTest, AndFilterRequiresAll) {
  auto lv = std::make_shared<LevelFilter>(
      std::unordered_set<LogLevel>{LogLevel::ERROR});
  auto src =
      std::make_shared<SourceFilter>(std::vector<std::string>{"Steam"}, false);
  AndFilter f{{lv, src}};
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::ERROR, "Steam")));
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::WARN, "Steam")));
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::ERROR, "GOG")));
}

TEST(CompositeFilterTest, EmptyAndAcceptsAll) {
  AndFilter f{{}};
  EXPECT_TRUE(f.matches(makeEntry()));
}

TEST(CompositeFilterTest, OrFilterAcceptsAny) {
  auto a = std::make_shared<LevelFilter>(
      std::unordered_set<LogLevel>{LogLevel::ERROR});
  auto b = std::make_shared<LevelFilter>(
      std::unordered_set<LogLevel>{LogLevel::WARN});
  OrFilter f{{a, b}};
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::ERROR)));
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::WARN)));
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::INFO)));
}

TEST(CompositeFilterTest, EmptyOrRejectsAll) {
  OrFilter f{{}};
  EXPECT_FALSE(f.matches(makeEntry()));
}

TEST(CompositeFilterTest, NotFilterInverts) {
  auto inner = std::make_shared<LevelFilter>(
      std::unordered_set<LogLevel>{LogLevel::ERROR});
  NotFilter f{inner};
  EXPECT_FALSE(f.matches(makeEntry(LogLevel::ERROR)));
  EXPECT_TRUE(f.matches(makeEntry(LogLevel::INFO)));
}
