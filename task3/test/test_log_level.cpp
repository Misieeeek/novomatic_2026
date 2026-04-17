#include <gtest/gtest.h>

import Logger.LogLevel;

using namespace logg;

TEST(LogLevelUtilsTest, FromStringRecognizesAllLevels) {
  EXPECT_EQ(LogLevelUtils::fromString("TRACE"), LogLevel::TRACE);
  EXPECT_EQ(LogLevelUtils::fromString("DEBUG"), LogLevel::DEBUG);
  EXPECT_EQ(LogLevelUtils::fromString("INFO"), LogLevel::INFO);
  EXPECT_EQ(LogLevelUtils::fromString("WARN"), LogLevel::WARN);
  EXPECT_EQ(LogLevelUtils::fromString("ERROR"), LogLevel::ERROR);
  EXPECT_EQ(LogLevelUtils::fromString("FATAL"), LogLevel::FATAL);
}

TEST(LogLevelUtilsTest, FromStringIsCaseInsensitive) {
  EXPECT_EQ(LogLevelUtils::fromString("info"), LogLevel::INFO);
  EXPECT_EQ(LogLevelUtils::fromString("Warn"), LogLevel::WARN);
  EXPECT_EQ(LogLevelUtils::fromString("eRrOr"), LogLevel::ERROR);
}

TEST(LogLevelUtilsTest, FromStringHandlesAliases) {
  EXPECT_EQ(LogLevelUtils::fromString("WARNING"), LogLevel::WARN);
  EXPECT_EQ(LogLevelUtils::fromString("ERR"), LogLevel::ERROR);
}

TEST(LogLevelUtilsTest, FromStringReturnsUnknownForInvalid) {
  EXPECT_EQ(LogLevelUtils::fromString("GARBAGE"), LogLevel::UNKNOWN);
  EXPECT_EQ(LogLevelUtils::fromString(""), LogLevel::UNKNOWN);
}

TEST(LogLevelUtilsTest, ToStringRoundTrip) {
  EXPECT_EQ(LogLevelUtils::toString(LogLevel::INFO), "INFO");
  EXPECT_EQ(LogLevelUtils::toString(LogLevel::ERROR), "ERROR");
  EXPECT_EQ(LogLevelUtils::toString(LogLevel::UNKNOWN), "UNKNOWN");
}
