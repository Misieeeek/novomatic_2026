module;

#include <atomic>
#include <string>
#include <unordered_map>

export module TicketMachine.Common;

export namespace ticket {
inline std::string generateID(std::string& prefix) {
  static std::unordered_map<std::string, std::atomic<int>> counter;
  return prefix + std::to_string(++counter[prefix]);
}
}  // namespace ticket
