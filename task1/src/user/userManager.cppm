module;

#include <atomic>
#include <memory>
#include <new>
#include <string>
#include <vector>

export module TicketMachine.UserManager;

import TicketMachine.User;

export namespace ticket {
class UserManager {
 public:
  static constexpr int MAX_USERS = 3;
  UserManager();

  bool addUser();
  bool canAddUser();
  std::vector<User*> getUsers();

  void cleanup();
  void stopAll();

 private:
  std::vector<std::unique_ptr<User>> users_;
  std::atomic<int> counter_{0};
};
}  // namespace ticket
