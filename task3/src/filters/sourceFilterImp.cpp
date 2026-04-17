module;

#include <algorithm>
#include <cctype>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

module Logger.SourceFilter;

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
}  // namespace

SourceFilter::SourceFilter(std::vector<std::string> sources, bool caseSensitive)
    : caseSensitive_{caseSensitive} {
  sources_.reserve(sources.size());
  for (auto& s : sources) {
    sources_.push_back(caseSensitive_ ? std::move(s) : toLower(s));
  }
}

bool SourceFilter::matches(const LogEntry& entry) const {
  if (sources_.empty()) return false;
  const auto& src = entry.source();
  if (caseSensitive_) {
    return std::find(sources_.begin(), sources_.end(), src) != sources_.end();
  }
  auto lowered = toLower(src);
  return std::find(sources_.begin(), sources_.end(), lowered) != sources_.end();
}
}  // namespace logg
