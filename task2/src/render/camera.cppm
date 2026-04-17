module;

#include <SFML/Graphics.hpp>

export module AutoLayout.Camera;

export namespace autol {
class Camera {
 public:
  Camera(float viewWidth, float viewHeight);

  void pan(float dx, float dy);
  void zoom(float factor, sf::Vector2f anchor);
  void reset(float viewWidth, float viewHeight);

  [[nodiscard]] sf::View getView() const;
  [[nodiscard]] float getZoomLevel() const;

 private:
  sf::View view_;
  float zoomLevel_ = 1.0f;

  static constexpr float cMinZoom_ = 0.1f;
  static constexpr float cMaxZoom_ = 5.0f;
};
}  // namespace autol
