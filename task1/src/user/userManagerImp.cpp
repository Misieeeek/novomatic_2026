module;

#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

module TicketMachine.UserManager;

import TicketMachine.User;
import TicketMachine.UserFsm;

namespace ticket {

UserManager::UserManager(IIDGenerator& idGen, UserDepsFactory depsFactory)
    : idGen_(idGen), depsFactory_(std::move(depsFactory)) {
  users_.reserve(MAX_USERS);
}

bool UserManager::addUser() {
  cleanup();
  if (!canAddUser()) return false;
  auto userID = idGen_.generate("U-");
  auto user = std::make_unique<User>(std::move(userID), depsFactory_());
  user->start();
  users_.push_back(std::move(user));
  return true;
}

bool UserManager::canAddUser() {
  cleanup();
  return users_.size() < MAX_USERS;
}

std::vector<User*> UserManager::getUsers() {
  std::vector<User*> result;
  result.reserve(users_.size());
  for (auto& u : users_) result.push_back(u.get());
  return result;
}

std::vector<IUserReadView*> UserManager::getReadViews() {
  std::vector<IUserReadView*> result;
  result.reserve(users_.size());
  for (auto& u : users_) result.push_back(u.get());
  return result;
}

void UserManager::cleanup() {
  std::erase_if(users_, [](const std::unique_ptr<User>& u) {
    return u->getStatus() == UserStatus::EXPIRED;
  });
}

void UserManager::stopAll() {
  for (auto& u : users_) u->cancel();
  users_.clear();
}

}  // namespace ticket
