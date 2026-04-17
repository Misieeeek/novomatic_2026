module;

#include <filesystem>
#include <fstream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

module Logger.FileLogReader;

import Logger.LogLevel;
import Logger.LogParser;
import Logger.LogEntry;

namespace logg {

FileLogReader::FileLogReader(std::filesystem::path path,
                             std::shared_ptr<ILogParser> parser)
    : path_{std::move(path)}, parser_{std::move(parser)} {
  if (!parser_) {
    throw std::invalid_argument{"FileLogReader: parser must not be null"};
  }
}

std::vector<LogEntry> FileLogReader::readAll() {
  std::ifstream file{path_};
  if (!file.is_open()) {
    throw std::runtime_error{"FileLogReader: cannot open file: " +
                             path_.string()};
  }

  std::vector<LogEntry> result;
  std::error_code ec;
  auto size = std::filesystem::file_size(path_, ec);
  if (!ec) {
    result.reserve(size / 80);
  }

  std::string line;
  line.reserve(256);
  while (std::getline(file, line)) {
    auto entry = parser_->parse(line);
    if (entry.has_value()) {
      result.push_back(std::move(*entry));
    }
  }
  return result;
}
}  // namespace logg
