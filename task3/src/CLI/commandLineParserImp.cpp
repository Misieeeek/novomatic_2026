module;

#include <optional>
#include <span>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

module Logger.cmdParser;

import Logger.LogLevel;
import Logger.LogParser;
import Logger.LogEntry;

namespace logg {
std::optional<LogEntry::TimePoint> parseTimeArg(std::string_view text) {
  std::string s{text};
  if (s.size() == 10) {
    s += "T00:00:00";
  } else if (s.size() == 13) {
    s += ":00:00";
  } else if (s.size() == 16) {
    s += ":00";
  }
  return LogParser::parseTimestamp(s);
}

std::string_view requireValue(std::span<const std::string_view> args,
                              std::size_t& i, std::string_view opt) {
  if (i + 1 >= args.size()) {
    throw std::invalid_argument{std::string{"Option "} + std::string{opt} +
                                " requires a value"};
  }
  return args[++i];
}

FilterCriteria CommandLineParser::parse(
    std::span<const std::string_view> args) const {
  FilterCriteria c;

  for (std::size_t i = 1; i < args.size(); ++i) {
    auto a = args[i];
    if (a == "--help" || a == "-h") {
      c.showHelp = true;
    } else if (a == "--file" || a == "-f") {
      c.inputFile = std::string{requireValue(args, i, a)};
    } else if (a == "--level" || a == "-l") {
      auto val = requireValue(args, i, a);
      auto lv = LogLevelUtils::fromString(val);
      c.levels.insert(lv);
    } else if (a == "--source" || a == "-s") {
      c.sources.emplace_back(requireValue(args, i, a));
    } else if (a == "--message" || a == "-m") {
      c.messagePattern = std::string{requireValue(args, i, a)};
    } else if (a == "--case-sensitive") {
      c.caseSensitive = true;
    } else if (a == "--source-case-sensitive") {
      c.sourceCaseSensitive = true;
    } else if (a == "--regex") {
      c.useRegex = true;
    } else if (a == "--whole-word") {
      c.wholeWord = true;
    } else if (a == "--from") {
      auto ts = parseTimeArg(requireValue(args, i, a));
      if (!ts.has_value()) {
        throw std::invalid_argument{"Invalid --from timestamp"};
      }
      c.timeFrom = ts;
    } else if (a == "--to") {
      auto ts = parseTimeArg(requireValue(args, i, a));
      if (!ts.has_value()) {
        throw std::invalid_argument{"Invalid --to timestamp"};
      }
      c.timeTo = ts;
    } else if (a == "--count") {
      c.countOnly = true;
    } else if (a == "--invert" || a == "-v") {
      c.invertMatch = true;
    } else if (a == "--any") {
      c.anyMatch = true;
    } else {
      throw std::invalid_argument{"Unknown option: " + std::string{a}};
    }
  }
  return c;
}

std::string CommandLineParser::helpText() {
  std::ostringstream oss;
  oss << "Log Analyzer - CLI log filtering tool\n\n"
      << "Usage: log_analyzer --file <path> [options]\n\n"
      << "Options:\n"
      << "  -f, --file <path>            Input log file (required)\n"
      << "  -l, --level <LEVEL>          Filter by level "
         "(TRACE|DEBUG|INFO|WARN|ERROR|FATAL)\n"
      << "                               Can be used multiple times\n"
      << "  -s, --source <name>          Filter by source (multiple allowed)\n"
      << "  -m, --message <pattern>      Filter by message content\n"
      << "      --case-sensitive         Case-sensitive message matching\n"
      << "      --source-case-sensitive  Case-sensitive source matching\n"
      << "      --regex                  Interpret --message as regex\n"
      << "      --whole-word             Match only whole words\n"
      << "      --from <timestamp>       Start of time range "
         "(YYYY-MM-DD[THH[:MM[:SS]]])\n"
      << "      --to   <timestamp>       End   of time range (inclusive)\n"
      << "      --count                  Print only count of matches\n"
      << "  -v, --invert                 Invert the match (print "
         "non-matching)\n"
      << "      --any                    Combine filters with OR instead of "
         "AND\n"
      << "  -h, --help                   Show this help text\n";
  return oss.str();
}
}  // namespace logg
