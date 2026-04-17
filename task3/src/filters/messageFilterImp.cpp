module;

#include <algorithm>
#include <cctype>
#include <memory>
#include <regex>
#include <stdexcept>
#include <string>
#include <utility>

module Logger.MessageFilter;

import Logger.LogEntry;

namespace logg {

namespace {
std::string toLower(std::string_view s) {
  std::string r;
  r.reserve(s.size());
  for (char c : s) {
    r.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
  }
  return r;
}

bool isWordChar(unsigned char c) { return std::isalnum(c) != 0 || c == '_'; }
}  // namespace

MessageFilter::MessageFilter(MessageFilterOptions options)
    : options_{std::move(options)} {
  if (options_.useRegex) {
    auto flags = std::regex::ECMAScript | std::regex::optimize;
    if (!options_.caseSensitive) {
      flags = flags | std::regex::icase;
    }
    try {
      regex_ = std::regex{options_.pattern, flags};
      regexReady_ = true;
    } catch (const std::regex_error& e) {
      throw std::invalid_argument{
          std::string{"MessageFilter: invalid regex: "} + e.what()};
    }
  } else if (!options_.caseSensitive) {
    patternLower_ = toLower(options_.pattern);
  }
}

bool MessageFilter::matches(const LogEntry& entry) const {
  const auto& msg = entry.message();

  if (options_.useRegex) {
    if (!regexReady_) return false;
    return std::regex_search(msg, regex_);
  }

  if (options_.wholeWord) {
    const auto& needle =
        options_.caseSensitive ? options_.pattern : patternLower_;
    if (needle.empty()) return true;

    if (options_.caseSensitive) {
      std::size_t pos = 0;
      while ((pos = msg.find(needle, pos)) != std::string::npos) {
        bool leftOk =
            (pos == 0) || !isWordChar(static_cast<unsigned char>(msg[pos - 1]));
        auto end = pos + needle.size();
        bool rightOk = (end >= msg.size()) ||
                       !isWordChar(static_cast<unsigned char>(msg[end]));
        if (leftOk && rightOk) return true;
        ++pos;
      }
      return false;
    } else {
      auto lowered = toLower(msg);
      std::size_t pos = 0;
      while ((pos = lowered.find(needle, pos)) != std::string::npos) {
        bool leftOk = (pos == 0) ||
                      !isWordChar(static_cast<unsigned char>(lowered[pos - 1]));
        auto end = pos + needle.size();
        bool rightOk = (end >= lowered.size()) ||
                       !isWordChar(static_cast<unsigned char>(lowered[end]));
        if (leftOk && rightOk) return true;
        ++pos;
      }
      return false;
    }
  }

  if (options_.caseSensitive) {
    return msg.find(options_.pattern) != std::string::npos;
  }
  return toLower(msg).find(patternLower_) != std::string::npos;
}

}  // namespace logg
