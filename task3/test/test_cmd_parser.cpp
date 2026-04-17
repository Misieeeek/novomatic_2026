#include <gtest/gtest.h>

#include <initializer_list>
#include <optional>
#include <span>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

import Logger.cmdParser;
import Logger.FilterCriteria;
import Logger.LogEntry;
import Logger.LogLevel;

using namespace logg;

namespace {
std::vector<std::string_view> makeArgs(
    std::initializer_list<std::string_view> args) {
  return std::vector<std::string_view>{args};
}
}  // namespace

TEST(CommandLineParserTest, ParsesInputFile) {
  CommandLineParser p;
  auto args = makeArgs({"app", "--file", "logs.txt"});
  auto crit = p.parse(args);
  EXPECT_EQ(crit.inputFile.string(), "logs.txt");
}

TEST(CommandLineParserTest, ParsesMultipleLevels) {
  CommandLineParser p;
  auto args = makeArgs(
      {"app", "--file", "l.txt", "--level", "ERROR", "--level", "WARN"});
  auto crit = p.parse(args);
  EXPECT_TRUE(crit.levels.contains(LogLevel::ERROR));
  EXPECT_TRUE(crit.levels.contains(LogLevel::WARN));
}

TEST(CommandLineParserTest, ParsesMultipleSources) {
  CommandLineParser p;
  auto args = makeArgs(
      {"app", "--file", "l.txt", "--source", "Steam", "--source", "GOG"});
  auto crit = p.parse(args);
  ASSERT_EQ(crit.sources.size(), 2u);
  EXPECT_EQ(crit.sources[0], "Steam");
  EXPECT_EQ(crit.sources[1], "GOG");
}

TEST(CommandLineParserTest, ParsesMessageOptions) {
  CommandLineParser p;
  auto args = makeArgs({"app", "--file", "l.txt", "--message", "hello",
                        "--case-sensitive", "--regex", "--whole-word"});
  auto crit = p.parse(args);
  ASSERT_TRUE(crit.messagePattern.has_value());
  EXPECT_EQ(*crit.messagePattern, "hello");
  EXPECT_TRUE(crit.caseSensitive);
  EXPECT_TRUE(crit.useRegex);
  EXPECT_TRUE(crit.wholeWord);
}

TEST(CommandLineParserTest, ParsesTimeRange) {
  CommandLineParser p;
  auto args = makeArgs({"app", "--file", "l.txt", "--from",
                        "2026-01-25T14:00:00", "--to", "2026-01-25T16:00:00"});
  auto crit = p.parse(args);
  EXPECT_TRUE(crit.timeFrom.has_value());
  EXPECT_TRUE(crit.timeTo.has_value());
}

TEST(CommandLineParserTest, ParsesPartialTimestamp) {
  CommandLineParser p;
  auto args = makeArgs({"app", "--file", "l.txt", "--from", "2026-01-25"});
  auto crit = p.parse(args);
  EXPECT_TRUE(crit.timeFrom.has_value());
}

TEST(CommandLineParserTest, ParsesFlags) {
  CommandLineParser p;
  auto args =
      makeArgs({"app", "--file", "l.txt", "--count", "--invert", "--any"});
  auto crit = p.parse(args);
  EXPECT_TRUE(crit.countOnly);
  EXPECT_TRUE(crit.invertMatch);
  EXPECT_TRUE(crit.anyMatch);
}

TEST(CommandLineParserTest, HelpFlag) {
  CommandLineParser p;
  auto args = makeArgs({"app", "--help"});
  auto crit = p.parse(args);
  EXPECT_TRUE(crit.showHelp);
}

TEST(CommandLineParserTest, ThrowsOnMissingArgValue) {
  CommandLineParser p;
  auto args = makeArgs({"app", "--file"});
  EXPECT_THROW(p.parse(args), std::invalid_argument);
}

TEST(CommandLineParserTest, ThrowsOnUnknownOption) {
  CommandLineParser p;
  auto args = makeArgs({"app", "--file", "l.txt", "--whatever"});
  EXPECT_THROW(p.parse(args), std::invalid_argument);
}

TEST(CommandLineParserTest, HelpTextNonEmpty) {
  EXPECT_FALSE(CommandLineParser::helpText().empty());
}
