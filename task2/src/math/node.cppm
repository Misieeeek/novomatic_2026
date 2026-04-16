module;

#include <string>

export module AutoLayout.Node;

import AutoLayout.Vec2;

export namespace autol {
class Node {
 public:
  Node(int id, std::string name, Vec2 position);

  [[nodiscard]] int getID() const;
  [[nodiscard]] const std::string& getName() const;
  [[nodiscard]] Vec2 getPosition() const;

  void setPosition(Vec2 position);

 private:
  int ID_;
  std::string name_;
  Vec2 position_;
};
}  // namespace autol
