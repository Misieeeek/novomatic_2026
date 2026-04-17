module;

export module AutoLayout.Layout;

import AutoLayout.Graph;
import AutoLayout.Vec2;
import AutoLayout.Node;

export namespace autol {

struct LayoutConfig {
  int iterations = 800;
  float repulsionStrength = 10000.0f;
  float attractionStrength = 0.01f;
  float initialTemperature = 200.0f;
  float coolingFactor = 0.97f;
  float minDistance = 1.0f;
  float canvasWidth = 1400.0f;
  float canvasHeight = 900.0f;
  float padding = 120.0f;
};

class ILayoutStrategy {
 public:
  virtual ~ILayoutStrategy() = default;
  virtual void apply(Graph& graph, const LayoutConfig& config) = 0;
};

class ForceDirectedLayout final : public ILayoutStrategy {
 public:
  void apply(Graph& graph, const LayoutConfig& config) override;

 private:
  void initializePositions(Graph& graph, const LayoutConfig& config);
  [[nodiscard]] Vec2 computeRepulsion(const Node& a, const Node& b,
                                      float k) const;
  [[nodiscard]] Vec2 computeAttraction(const Node& from, const Node& to,
                                       float k) const;
  void normalizeToCanvas(Graph& graph, const LayoutConfig& config);
};
}  // namespace autol
