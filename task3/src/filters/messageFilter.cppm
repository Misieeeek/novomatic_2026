module;

#include <regex>
#include <string>

export module Logger.MessageFilter;

import Logger.ILogFilter;
import Logger.LogEntry;

export namespace logg {

struct MessageFilterOptions {
  std::string pattern;
  bool caseSensitive = false;
  bool useRegex = false;
  bool wholeWord = false;
};

class MessageFilter final : public ILogFilter {
 public:
  explicit MessageFilter(MessageFilterOptions options);

  [[nodiscard]] bool matches(const LogEntry& entry) const override;

 private:
  MessageFilterOptions options_;
  std::string patternLower_;
  std::regex regex_;
  bool regexReady_{false};
};
}  // namespace logg
