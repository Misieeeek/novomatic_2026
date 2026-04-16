module;

export module AutoLayout.Render;

export namespace autol {
class IRender {
 public:
  virtual ~IRender() = default;
  virtual void render() = 0;
};
}  // namespace autol
