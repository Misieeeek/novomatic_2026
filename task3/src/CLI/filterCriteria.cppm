module;

#include <filesystem>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

export module Logger.FilterCriteria;

import Logger.LogLevel;
import Logger.LogEntry;

export namespace logg {
struct FilterCriteria {
  std::filesystem::path inputFile;

  std::unordered_set<LogLevel> levels;
  std::vector<std::string> sources;
  std::optional<std::string> messagePattern;
  bool caseSensitive = false;
  bool useRegex = false;
  bool wholeWord = false;
  bool sourceCaseSensitive = false;

  std::optional<LogEntry::TimePoint> timeFrom;
  std::optional<LogEntry::TimePoint> timeTo;

  bool countOnly = false;
  bool invertMatch = false;
  bool anyMatch = false;

  bool showHelp = false;
};
}  // namespace logg
