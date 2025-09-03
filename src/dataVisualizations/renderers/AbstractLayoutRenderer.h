
// Base class for layout renderers that arrange child visualizations and orchestrate their rendering.
#pragma once
#include <memory>
#include <stdexcept>
#include <vector>

#include "AbstractDataVisualizationRenderer.h"
#include "DataVisualizationRendererFactory.h" // via include directories
#include "DataVisualizationRendererFactorySingleton.h"

class AbstractLayout;
class AbstractDataVisualization;
class AbstractLayoutRenderer : public AbstractDataVisualizationRenderer {
public:
  // Construct with a concrete layout instance.
  explicit AbstractLayoutRenderer(std::shared_ptr<AbstractLayout> layout);
  virtual ~AbstractLayoutRenderer() = default;
  // Bind dataset and invalidate internal renderer cache when changed.
  void setDataSet(std::shared_ptr<const DataSet> ds) override;
  // Layouts render their arranged child visualizations.
  void render() const override = 0;
  // Implemented by concrete layouts to position/merge ranges across children.
  virtual void layoutVisualizations(
      const std::vector<std::shared_ptr<AbstractDataVisualization>> &v) = 0;
  void layout();

protected:
  // Access current visualizations from the bound layout.
  virtual const std::vector<std::shared_ptr<AbstractDataVisualization>> &
  getVisualizations() const = 0;
  // Iterate cached child renderers and call render().
  void renderVisualizations(
      const std::vector<std::shared_ptr<AbstractDataVisualization>> &v) const;
  const std::shared_ptr<AbstractLayout> &getLayoutBase() const noexcept {
    return _layout;
  }
  template <class T> std::shared_ptr<T> layoutAs() const {
    auto c = std::dynamic_pointer_cast<T>(_layout);
    if (!c)
      throw std::runtime_error("Layout type mismatch");
    return c;
  }
  const std::vector<std::unique_ptr<AbstractDataVisualizationRenderer>> &
  getDataVisualizationRenderers() const;
  void ensureRendererCacheAligned() const;
  bool isValidToRender() const override;

private:
  void createDataVisualizationRenderers() const;
  std::shared_ptr<AbstractLayout> _layout;
  mutable std::vector<std::unique_ptr<AbstractDataVisualizationRenderer>>
      dataVisualizationRenderers;
  mutable std::vector<std::weak_ptr<AbstractDataVisualization>>
      cachedVisualizationKeys;
};
