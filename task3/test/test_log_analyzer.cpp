
#include <gtest/gtest.h>

#include <chrono>

import Logger.LogAnalyzer;
import Logger.LogLevel;
import Logger.LogEntry;
import Logger.LevelFilter;

using namespace logg;

namespace {
LogEntry make(LogLevel lv) {
  return LogEntry{std::chrono::system_clock::now(), lv, "S", "M"};
}
}  // namespace

TEST(LogAnalyzerTest, FiltersEntries) {
  std::vector<LogEntry> entries{make(LogLevel::ERROR), make(LogLevel::INFO),
                                make(LogLevel::WARN), make(LogLevel::ERROR)};
  LevelFilter f{{LogLevel::ERROR}};
  LogAnalyzer analyzer;
  auto result = analyzer.filter(entries, f);
  EXPECT_EQ(result.size(), 2u);
  for (const auto& e : result) {
    EXPECT_EQ(e.level(), LogLevel::ERROR);
  }
}

TEST(LogAnalyzerTest, CountsMatching) {
  std::vector<LogEntry> entries{make(LogLevel::ERROR), make(LogLevel::INFO),
                                make(LogLevel::ERROR)};
  LevelFilter f{{LogLevel::ERROR}};
  LogAnalyzer analyzer;
  EXPECT_EQ(analyzer.count(entries, f), 2u);
}

TEST(LogAnalyzerTest, EmptyInputProducesEmptyOutput) {
  LevelFilter f{{LogLevel::ERROR}};
  LogAnalyzer analyzer;
  EXPECT_TRUE(analyzer.filter({}, f).empty());
  EXPECT_EQ(analyzer.count({}, f), 0u);
}
