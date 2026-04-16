module;

#include <SFML/Graphics.hpp>
#include <utility>
#include <vector>

export module AutoLayout.Render;

import AutoLayout.Graph;

export namespace autol {
class IRender {
 public:
  virtual ~IRender() = default;
  virtual void render(const Graph& graph) = 0;
};

class SFMLRenderer final : public IRender {
 public:
  explicit SFMLRenderer(unsigned int width = 1920, unsigned int height = 1080);

  void render(const Graph& graph) override;

 private:
  void drawBackground(sf::RenderTexture& texture) const;
  void drawEdges(sf::RenderTexture& texture, const Graph& graph,
                 const std::vector<std::pair<sf::Vector2f, sf::FloatRect>>&
                     nodeInfo) const;
  void drawNodes(
      sf::RenderTexture& texture, const Graph& graph,
      std::vector<std::pair<sf::Vector2f, sf::FloatRect>>& nodeInfo) const;
  void drawTitle(sf::RenderTexture& texture) const;

  sf::Font font_;
  unsigned int width_;
  unsigned int height_;

  static constexpr const char* kFontPath =
      "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
};
}  // namespace autol
