module;
#include <atomic>

export module TicketMachine.Pool;

export namespace ticket {

class ITicketPool {
 public:
  virtual ~ITicketPool() = default;
  virtual bool take() = 0;
  virtual void release() = 0;
  virtual int available() const = 0;
};

class TicketPool : public ITicketPool {
 public:
  explicit TicketPool(int initial = 10) : counter_(initial) {}
  bool take() override;
  void release() override;
  int available() const override { return counter_.load(); }

 private:
  std::atomic<int> counter_;
};

}  // namespace ticket
