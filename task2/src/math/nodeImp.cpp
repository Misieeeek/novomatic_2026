module;

#include <string>

module AutoLayout.Node;

import AutoLayout.Vec2;

namespace autol {
Node::Node(int id, std::string name, Vec2 position)
    : ID_(id), name_(std::move(name)), position_(position) {}

int Node::getID() const { return ID_; }

const std::string& Node::getName() const { return name_; }

Vec2 Node::getPosition() const { return position_; }

void Node::setPosition(Vec2 position) { position_ = position; }

}  // namespace autol
