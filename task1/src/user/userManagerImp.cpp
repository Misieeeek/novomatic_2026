module;

#include <memory>
#include <new>
#include <string>
#include <vector>

module TicketMachine.UserManager;

import TicketMachine.User;
import TicketMachine.Common;

namespace ticket {
UserManager::UserManager() { users_.reserve(MAX_USERS); }

bool UserManager::addUser() {
  cleanup();
  if (!canAddUser()) {
    return false;
  }
  std::string prefix{"U-"};
  auto userID = generateID(prefix);
  users_.push_back(std::make_unique<User>(userID));
  users_.back()->start();
  return true;
}

std::vector<User*> UserManager::getUsers() {
  std::vector<User*> result;
  for (auto& u : users_) {
    result.push_back(u.get());
  }
  return result;
}

bool UserManager::canAddUser() {
  cleanup();
  return users_.size() < MAX_USERS;
}

void UserManager::cleanup() {
  std::erase_if(users_, [](const std::unique_ptr<User>& u) {
    auto s = u->getStatus();
    return s == UserStatus::EXPIRED || s == UserStatus::DONE ||
           s == UserStatus::ERROR;
  });
}

void UserManager::stopAll() { users_.clear(); }
}  // namespace ticket
