module;

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/PrimitiveType.hpp>
#include <cmath>

module AutoLayout.EdgeDraw;

namespace autol {

sf::Vector2f EdgeDrawable::clipToRect(sf::Vector2f origin, sf::Vector2f target,
                                      sf::FloatRect rect) const {
  float cx = rect.position.x + rect.size.x / 2.0f;
  float cy = rect.position.y + rect.size.y / 2.0f;
  float hw = rect.size.x / 2.0f + 4.0f;
  float hh = rect.size.y / 2.0f + 4.0f;

  sf::Vector2f dir = target - origin;
  float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
  if (len < 1e-6f) return origin;
  dir /= len;

  float tMin = len;

  if (std::abs(dir.x) > 1e-6f) {
    float t1 = ((cx - hw) - origin.x) / dir.x;
    float t2 = ((cx + hw) - origin.x) / dir.x;
    for (float t : {t1, t2}) {
      if (t > 0 && t < tMin) {
        float yHit = origin.y + dir.y * t;
        if (yHit >= cy - hh && yHit <= cy + hh) tMin = t;
      }
    }
  }
  if (std::abs(dir.y) > 1e-6f) {
    float t1 = ((cy - hh) - origin.y) / dir.y;
    float t2 = ((cy + hh) - origin.y) / dir.y;
    for (float t : {t1, t2}) {
      if (t > 0 && t < tMin) {
        float xHit = origin.x + dir.x * t;
        if (xHit >= cx - hw && xHit <= cx + hw) tMin = t;
      }
    }
  }

  return origin + dir * tMin;
}

EdgeDrawable::EdgeDrawable(sf::Vector2f from, sf::Vector2f to,
                           sf::FloatRect fromBounds, sf::FloatRect toBounds) {
  sf::Vector2f start = clipToRect(from, to, fromBounds);
  sf::Vector2f end = clipToRect(to, from, toBounds);

  sf::Color lineColor(140, 170, 220);
  line_[0] = sf::Vertex(start, lineColor);
  line_[1] = sf::Vertex(end, lineColor);

  sf::Vector2f dir = end - start;
  float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
  if (len < 1e-6f) {
    arrowHead_.setPointCount(0);
    return;
  }
  dir /= len;

  sf::Vector2f perp(-dir.y, dir.x);
  sf::Vector2f tip = end;
  sf::Vector2f left = tip - dir * cArrowSize_ + perp * (cArrowSize_ * 0.4f);
  sf::Vector2f right = tip - dir * cArrowSize_ - perp * (cArrowSize_ * 0.4f);

  arrowHead_.setPointCount(3);
  arrowHead_.setPoint(0, tip);
  arrowHead_.setPoint(1, left);
  arrowHead_.setPoint(2, right);
  arrowHead_.setFillColor(lineColor);
}

void EdgeDrawable::draw(sf::RenderTarget& target,
                        sf::RenderStates states) const {
  target.draw(line_.data(), line_.size(), sf::PrimitiveType::Lines, states);
  if (arrowHead_.getPointCount() > 0) {
    target.draw(arrowHead_, states);
  }
}
}  // namespace autol
