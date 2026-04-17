module;

#include <filesystem>

export module AutoLayout.Loader;

import AutoLayout.Graph;

export namespace autol {

class IGraphLoader {
 public:
  virtual ~IGraphLoader() = default;
  [[nodiscard]] virtual Graph load(const std::filesystem::path& path) const = 0;
};

class JsonGraphLoader final : public IGraphLoader {
 public:
  [[nodiscard]] Graph load(const std::filesystem::path& path) const override;
};
}  // namespace autol
