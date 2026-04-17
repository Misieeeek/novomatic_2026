module;

#include <SFML/Graphics.hpp>
#include <string_view>
#include <utility>
#include <vector>

export module AutoLayout.Render;

import AutoLayout.Camera;
import AutoLayout.Graph;

export namespace autol {
class IRender {
 public:
  virtual ~IRender() = default;
  virtual void render(const Graph& graph) = 0;
  virtual void display(const Graph& graph) = 0;
  virtual void setOutputPath(const std::filesystem::path& output) = 0;
};

struct NodeInfo {
  sf::Vector2f center;
  sf::FloatRect bounds;
};

using NodeInfoList = std::unordered_map<int, NodeInfo>;

class SFMLRender final : public IRender {
 public:
  explicit SFMLRender(unsigned int width = 1920, unsigned int height = 1080);
  void display(const Graph& graph) override;
  void render(const Graph& graph) override;
  void setOutputPath(const std::filesystem::path& output);

 private:
  void drawBackground(sf::RenderTarget& target, float viewWidth,
                      float viewHeight) const;
  void drawScene(sf::RenderTarget& target, const Graph& graph) const;
  void drawNodes(sf::RenderTarget& target, const Graph& graph,
                 NodeInfoList& nodeMap) const;
  void drawEdges(sf::RenderTarget& target, const Graph& graph,
                 const NodeInfoList& nodeMap) const;
  void drawTitle(sf::RenderTexture& texture) const;
  void drawHUD(sf::RenderTarget& target, const Camera& camera) const;

  void handleEvents(sf::RenderWindow& window, Camera& camera, bool& running);

  sf::Font font_;
  unsigned int width_;
  unsigned int height_;
  std::filesystem::path outputPath_;
  static constexpr const std::string_view cFontPath_{"assets/fonts/Roboto.ttf"};
  static constexpr float cZoomStep_ = 1.15f;
};
}  // namespace autol
