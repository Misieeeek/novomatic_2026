module;

#include <SFML/Graphics.hpp>

export module AutoLayout.NodeDraw;

import AutoLayout.Node;

export namespace autol {
class NodeDrawable : public sf::Drawable {
 public:
  NodeDrawable(const Node& node, const sf::Font& font);

  [[nodiscard]] sf::Vector2f getCenter() const;
  [[nodiscard]] sf::FloatRect getBounds() const;

 protected:
  void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

 private:
  sf::RectangleShape shape_;
  sf::Text label_;
  sf::Vector2f center_;

  static constexpr float cCornerRadius_ = 8.0f;
  static constexpr float cPaddingX_ = 24.0f;
  static constexpr float cPaddingY_ = 14.0f;
  static constexpr unsigned int cFontSize_ = 16;
};
}  // namespace autol
