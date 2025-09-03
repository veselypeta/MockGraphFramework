
// Renderer for XY layouts: unifies child X/Y ranges and wires them into child renderers.
#pragma once
#include <memory>

#include "AbstractLayoutRenderer.h"
#include "AbstractRange.h"

class LayoutXYRenderer : public AbstractLayoutRenderer {
public:
  // Construct with LayoutXY model.
  explicit LayoutXYRenderer(std::shared_ptr<class LayoutXY> l);
  void render() const final;
  // Compute unified ranges and propagate to children.
  void layoutVisualizations(
      const std::vector<std::shared_ptr<class AbstractDataVisualization>> &)
      final;

protected:
  const std::vector<std::shared_ptr<class AbstractDataVisualization>> &
  getVisualizations() const final;

private:
  std::shared_ptr<AbstractRange> xAxisRange;
  std::shared_ptr<AbstractRange> yAxisRange;
  static std::string describeRangeType(const std::shared_ptr<AbstractRange> &r);
  void renderCachedVisualizations() const;
};
