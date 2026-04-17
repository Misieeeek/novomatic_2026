module;

#include <SFML/Graphics.hpp>
#include <string_view>
#include <utility>
#include <vector>

export module AutoLayout.Render;

import AutoLayout.Graph;

export namespace autol {
class IRender {
 public:
  virtual ~IRender() = default;
  virtual void render(const Graph& graph) = 0;
  virtual void setOutputPath(const std::filesystem::path& output) = 0;
};

struct NodeInfo {
  sf::Vector2f center;
  sf::FloatRect bounds;
};

using NodeInfoList = std::vector<NodeInfo>;

class SFMLRender final : public IRender {
 public:
  explicit SFMLRender(unsigned int width = 1920, unsigned int height = 1080);

  void render(const Graph& graph) override;
  void setOutputPath(const std::filesystem::path& output);

 private:
  void drawBackground(sf::RenderTexture& texture) const;
  void drawEdges(sf::RenderTexture& texture, const Graph& graph,
                 const NodeInfoList& nodeInfo) const;
  void drawNodes(sf::RenderTexture& texture, const Graph& graph,
                 NodeInfoList& nodeInfo) const;
  void drawTitle(sf::RenderTexture& texture) const;

  sf::Font font_;
  unsigned int width_;
  unsigned int height_;
  std::filesystem::path outputPath_;
  static constexpr const std::string_view cFontPath_{"assets/fonts/Roboto.ttf"};
};
}  // namespace autol
