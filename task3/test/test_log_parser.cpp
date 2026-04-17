#include <gtest/gtest.h>

import Logger.LogParser;
import Logger.LogLevel;

using namespace logg;

TEST(LogParserTest, ParsesValidLine) {
  LogParser parser;
  auto result =
      parser.parse("[2026-01-25T15:00:00] [ERROR] [Steam] Cyberpunky");
  ASSERT_TRUE(result.has_value());
  EXPECT_EQ(result->level(), LogLevel::ERROR);
  EXPECT_EQ(result->source(), "Steam");
  EXPECT_EQ(result->message(), "Cyberpunky");
}

TEST(LogParserTest, ParsesLineWithLeadingWhitespace) {
  LogParser parser;
  auto result =
      parser.parse(" [2026-10-25T15:25:00] [INFO] [Steam] Prices are down");
  ASSERT_TRUE(result.has_value());
  EXPECT_EQ(result->level(), LogLevel::INFO);
  EXPECT_EQ(result->source(), "Steam");
  EXPECT_EQ(result->message(), "Prices are down");
}

TEST(LogParserTest, ParsesMessageWithSpaces) {
  LogParser parser;
  auto result =
      parser.parse("[2026-10-25T15:15:30] [INFO] [EPIC] No free games for u?");
  ASSERT_TRUE(result.has_value());
  EXPECT_EQ(result->message(), "No free games for u?");
}

TEST(LogParserTest, ParsesUnknownLogLevel) {
  LogParser parser;
  auto result = parser.parse("[2026-01-25T15:00:00] [WEIRD] [Src] msg");
  ASSERT_TRUE(result.has_value());
  EXPECT_EQ(result->level(), LogLevel::UNKNOWN);
}

TEST(LogParserTest, RejectsEmptyLine) {
  LogParser parser;
  EXPECT_FALSE(parser.parse("").has_value());
  EXPECT_FALSE(parser.parse("   ").has_value());
}

TEST(LogParserTest, RejectsMalformedLine) {
  LogParser parser;
  EXPECT_FALSE(parser.parse("not a log entry").has_value());
  EXPECT_FALSE(parser.parse("[2026-01-25T15:00:00] no brackets").has_value());
  EXPECT_FALSE(parser.parse("[2026-01-25T15:00:00] [INFO]").has_value());
}

TEST(LogParserTest, RejectsInvalidTimestamp) {
  LogParser parser;
  EXPECT_FALSE(parser.parse("[invalid-ts] [INFO] [Src] msg").has_value());
}

TEST(LogParserTest, EmptyMessageIsAllowed) {
  LogParser parser;
  auto result = parser.parse("[2026-01-25T15:00:00] [INFO] [Src] ");
  ASSERT_TRUE(result.has_value());
  EXPECT_EQ(result->message(), "");
}
