module;

#include <filesystem>
#include <memory>
#include <vector>

export module Logger.FileLogReader;

import Logger.LogParser;
import Logger.LogEntry;
import Logger.LogLevel;

export namespace logg {

class ILogReader {
 public:
  virtual ~ILogReader() = default;
  [[nodiscard]] virtual std::vector<LogEntry> readAll() = 0;
};

class FileLogReader final : public ILogReader {
 public:
  FileLogReader(std::filesystem::path path, std::shared_ptr<ILogParser> parser);

  [[nodiscard]] std::vector<LogEntry> readAll() override;

 private:
  std::filesystem::path path_;
  std::shared_ptr<ILogParser> parser_;
};
}  // namespace logg
