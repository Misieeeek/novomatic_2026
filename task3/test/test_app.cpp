#include <gtest/gtest.h>

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string_view>
#include <vector>

import Logger.App;

using namespace logg;

namespace {
class TempFile {
 public:
  explicit TempFile(const std::string& content) {
    path_ = std::filesystem::temp_directory_path() /
            ("log_analyzer_app_test_" + std::to_string(::getpid()) + "_" +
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

class StdoutCapture {
 public:
  StdoutCapture() : orig_{std::cout.rdbuf(ss_.rdbuf())} {}
  ~StdoutCapture() { std::cout.rdbuf(orig_); }
  std::string str() const { return ss_.str(); }

 private:
  std::stringstream ss_;
  std::streambuf* orig_;
};
}  // namespace

TEST(AppTest, HelpFlagExitsSuccessfully) {
  App app;
  std::vector<std::string_view> args{"app", "--help"};
  StdoutCapture cap;
  EXPECT_EQ(app.run(args), 0);
  EXPECT_FALSE(cap.str().empty());
}

TEST(AppTest, MissingFileReturnsError) {
  App app;
  std::vector<std::string_view> args{"app"};
  EXPECT_NE(app.run(args), 0);
}

TEST(AppTest, NonexistentFileReturnsError) {
  App app;
  std::vector<std::string_view> args{"app", "--file", "/no/such/file.txt"};
  EXPECT_NE(app.run(args), 0);
}

TEST(AppTest, FiltersByLevel) {
  TempFile file{
      "[2026-01-25T15:00:00] [ERROR] [Steam] Cyberpunky\n"
      "[2026-01-25T15:05:12] [WARN] [GOG] Witcher 4\n"
      "[2026-10-25T15:15:30] [INFO] [EPIC] No free games for u?\n"};
  auto pathStr = file.path().string();
  App app;
  std::vector<std::string_view> args{"app", "--file", pathStr, "--level",
                                     "ERROR"};
  StdoutCapture cap;
  EXPECT_EQ(app.run(args), 0);
  auto output = cap.str();
  EXPECT_NE(output.find("Cyberpunky"), std::string::npos);
  EXPECT_EQ(output.find("Witcher 4"), std::string::npos);
  EXPECT_EQ(output.find("No free games"), std::string::npos);
}

TEST(AppTest, CountOnlyOutputsNumber) {
  TempFile file{
      "[2026-01-25T15:00:00] [ERROR] [Steam] A\n"
      "[2026-01-25T15:05:12] [WARN] [GOG] B\n"
      "[2026-10-25T15:15:30] [INFO] [EPIC] C\n"};
  auto pathStr = file.path().string();
  App app;
  std::vector<std::string_view> args{"app", "--file", pathStr, "--count"};
  StdoutCapture cap;
  EXPECT_EQ(app.run(args), 0);
  EXPECT_NE(cap.str().find("3"), std::string::npos);
}
