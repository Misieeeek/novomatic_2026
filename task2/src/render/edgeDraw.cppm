module;

#include <SFML/Graphics.hpp>
#include <array>

export module AutoLayout.EdgeDraw;

import AutoLayout.Vec2;

export namespace autol {
class EdgeDrawable : public sf::Drawable {
 public:
  EdgeDrawable(sf::Vector2f from, sf::Vector2f to, sf::FloatRect fromBounds,
               sf::FloatRect toBounds);

 protected:
  void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

 private:
  sf::Vector2f clipToRect(sf::Vector2f origin, sf::Vector2f target,
                          sf::FloatRect rect) const;

  std::array<sf::Vertex, 2> line_;
  sf::ConvexShape arrowHead_;

  static constexpr float cArrowSize_ = 12.0f;
  static constexpr float cLineThickness_ = 2.0f;
};
}  // namespace autol
