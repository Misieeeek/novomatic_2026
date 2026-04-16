module;
#include <atomic>
#include <functional>
#include <memory>
#include <string>
#include <typeinfo>
#include <vector>

export module TicketMachine.UserManager;

import TicketMachine.User;
import TicketMachine.Common;

export namespace ticket {

using UserDepsFactory = std::function<UserDeps()>;

class UserManager {
 public:
  static constexpr int MAX_USERS = 3;

  UserManager(IIDGenerator& idGen, UserDepsFactory depsFactory);

  bool addUser();
  bool canAddUser();
  std::vector<IUserReadView*> getReadViews();
  std::vector<User*> getUsers();
  void cleanup();
  void stopAll();

 private:
  IIDGenerator& idGen_;
  UserDepsFactory depsFactory_;
  std::vector<std::unique_ptr<User>> users_;
};

}  // namespace ticket
