module;

#include <atomic>
#include <mutex>
#include <string>
#include <unordered_map>

export module TicketMachine.Common;

export namespace ticket {
inline std::string generateID(const std::string& prefix) {
  static std::unordered_map<std::string, int> counter;
  static std::mutex mtx;

  std::lock_guard<std::mutex> lock(mtx);
  return prefix + std::to_string(++counter[prefix]);
}
}  // namespace ticket
