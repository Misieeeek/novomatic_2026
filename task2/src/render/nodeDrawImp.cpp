module;

#include <SFML/Graphics.hpp>
#include <algorithm>

module AutoLayout.NodeDraw;

namespace autol {

NodeDrawable::NodeDrawable(const Node& node, const sf::Font& font)
    : label_(font) {
  label_.setFont(font);
  label_.setString(node.getName());
  label_.setCharacterSize(cFontSize_);
  label_.setFillColor(sf::Color::White);

  sf::FloatRect textBounds = label_.getLocalBounds();
  float boxW = textBounds.size.x + 2.0f * cPaddingX_;
  float boxH = textBounds.size.y + 2.0f * cPaddingY_;

  center_ = {node.getPosition().x, node.getPosition().y};

  shape_.setSize({boxW, boxH});
  shape_.setOrigin(sf::Vector2f(boxW / 2.0f, boxH / 2.0f));
  shape_.setPosition(center_);
  shape_.setFillColor(sf::Color(60, 90, 160));
  shape_.setOutlineColor(sf::Color(100, 140, 220));
  shape_.setOutlineThickness(2.0f);
  label_.setOrigin(
      sf::Vector2f(textBounds.position.x + textBounds.size.x / 2.0f,
                   textBounds.position.y + textBounds.size.y / 2.0f));
  label_.setPosition(center_);
}

sf::Vector2f NodeDrawable::getCenter() const { return center_; }

sf::FloatRect NodeDrawable::getBounds() const {
  return shape_.getGlobalBounds();
}

void NodeDrawable::draw(sf::RenderTarget& target,
                        sf::RenderStates states) const {
  target.draw(shape_, states);
  target.draw(label_, states);
}
}  // namespace autol
