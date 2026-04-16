module;
#include <atomic>
#include <chrono>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>

export module TicketMachine.Common;

export namespace ticket {

class IClock {
 public:
  using TimePoint = std::chrono::steady_clock::time_point;
  virtual ~IClock() = default;
  virtual TimePoint now() const = 0;
};

class SteadyClock : public IClock {
 public:
  TimePoint now() const override { return std::chrono::steady_clock::now(); }
};

class IIDGenerator {
 public:
  virtual ~IIDGenerator() = default;
  virtual std::string generate(const std::string& prefix) = 0;
};

class SequentialIDGenerator : public IIDGenerator {
 public:
  std::string generate(const std::string& prefix) override {
    std::lock_guard<std::mutex> lock(mtx_);
    return prefix + std::to_string(++counter_[prefix]);
  }

 private:
  std::mutex mtx_;
  std::unordered_map<std::string, int> counter_;
};

struct TimingConfig {
  std::chrono::seconds userSessionTimeout{60};
  std::chrono::seconds paymentTimeout{60};
  std::chrono::milliseconds reservationRetryDelay{500};
  std::chrono::seconds tuiRefreshInterval{1};
  std::chrono::seconds warningDisplayDuration{5};
};

}  // namespace ticket
