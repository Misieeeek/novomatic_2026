#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <memory>

import Logger.FileLogReader;
import Logger.LogParser;
import Logger.LogLevel;
import Logger.LogEntry;

using namespace logg;

namespace {
class TempFile {
 public:
  explicit TempFile(const std::string& content) {
    path_ = std::filesystem::temp_directory_path() /
            ("log_analyzer_test_" + std::to_string(::getpid()) + "_" +
             std::to_string(counter_++) + ".txt");
    std::ofstream ofs(path_);
    ofs << content;
  }
  ~TempFile() {
    std::error_code ec;
    std::filesystem::remove(path_, ec);
  }
  TempFile(const TempFile&) = delete;
  TempFile& operator=(const TempFile&) = delete;

  const std::filesystem::path& path() const { return path_; }

 private:
  std::filesystem::path path_;
  static inline int counter_ = 0;
};
}  // namespace

TEST(FileLogReaderTest, ReadsValidFile) {
  TempFile file{
      "[2026-01-25T15:00:00] [ERROR] [Steam] Cyberpunky\n"
      "[2026-01-25T15:05:12] [WARN] [GOG] Witcher 4\n"
      "[2026-10-25T15:15:30] [INFO] [EPIC] No free games for u?\n"};

  auto parser = std::make_shared<LogParser>();
  FileLogReader reader{file.path(), parser};
  auto entries = reader.readAll();

  ASSERT_EQ(entries.size(), 3u);
  EXPECT_EQ(entries[0].level(), LogLevel::ERROR);
  EXPECT_EQ(entries[1].source(), "GOG");
  EXPECT_EQ(entries[2].message(), "No free games for u?");
}

TEST(FileLogReaderTest, SkipsInvalidLines) {
  TempFile file{
      "[2026-01-25T15:00:00] [ERROR] [Steam] Cyberpunky\n"
      "this is garbage\n"
      "\n"
      "[2026-01-25T15:05:12] [WARN] [GOG] Witcher 4\n"};

  auto parser = std::make_shared<LogParser>();
  FileLogReader reader{file.path(), parser};
  auto entries = reader.readAll();

  EXPECT_EQ(entries.size(), 2u);
}

TEST(FileLogReaderTest, ThrowsOnMissingFile) {
  auto parser = std::make_shared<LogParser>();
  FileLogReader reader{"/nonexistent/__log_analyzer__.txt", parser};
  EXPECT_THROW(reader.readAll(), std::runtime_error);
}

TEST(FileLogReaderTest, HandlesEmptyFile) {
  TempFile file{""};
  auto parser = std::make_shared<LogParser>();
  FileLogReader reader{file.path(), parser};
  EXPECT_TRUE(reader.readAll().empty());
}
