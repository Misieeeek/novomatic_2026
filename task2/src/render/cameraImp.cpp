module;

#include <SFML/Graphics.hpp>
#include <algorithm>

module AutoLayout.Camera;

namespace autol {

Camera::Camera(float viewWidth, float viewHeight) {
  view_.setSize({viewWidth, viewHeight});
  view_.setCenter({viewWidth / 2.0f, viewHeight / 2.0f});
}

void Camera::pan(float dx, float dy) {
  view_.move({-dx / zoomLevel_, -dy / zoomLevel_});
}

void Camera::zoom(float factor, sf::Vector2f anchor) {
  float newZoom = zoomLevel_ * factor;
  newZoom = std::clamp(newZoom, cMinZoom_, cMaxZoom_);

  float actualFactor = newZoom / zoomLevel_;
  zoomLevel_ = newZoom;

  sf::Vector2f center = view_.getCenter();
  sf::Vector2f diff = anchor - center;
  sf::Vector2f newCenter = center + diff * (1.0f - 1.0f / actualFactor);

  view_.setCenter(newCenter);
  view_.setSize(
      {view_.getSize().x / actualFactor, view_.getSize().y / actualFactor});
}

void Camera::reset(float viewWidth, float viewHeight) {
  zoomLevel_ = 1.0f;
  view_.setSize({viewWidth, viewHeight});
  view_.setCenter({viewWidth / 2.0f, viewHeight / 2.0f});
}

sf::View Camera::getView() const { return view_; }

float Camera::getZoomLevel() const { return zoomLevel_; }
}  // namespace autol
