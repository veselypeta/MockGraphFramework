
// LayoutXYRenderer: orchestrates XY child renderers and unifies axis ranges.
#include "LayoutXYRenderer.h"

#include <iostream>

#include "AbstractDataVisualization.h"
#include "AbstractXYDataVisualizationRenderer.h"
#include "LayoutXY.h"

LayoutXYRenderer::LayoutXYRenderer(std::shared_ptr<LayoutXY> l)
    : AbstractLayoutRenderer(std::move(l)) {}

void LayoutXYRenderer::render() const {

  std::cout << "Rendering LayoutXY:" << std::endl;
  std::cout << "  X Axis: " << describeRangeType(xAxisRange) << std::endl;
  std::cout << "  Y Axis: " << describeRangeType(yAxisRange) << std::endl;

  if (isValidToRender())
    renderCachedVisualizations();
}

void LayoutXYRenderer::layoutVisualizations(
    const std::vector<std::shared_ptr<AbstractDataVisualization>> &) {

  ensureRendererCacheAligned();

  const auto &renderers = getDataVisualizationRenderers();
  if (renderers.empty())
    return;

  std::shared_ptr<AbstractRange> unifiedX;
  std::shared_ptr<AbstractRange> unifiedY;
  for (const auto &renderer : renderers) {
    auto *xy =
        dynamic_cast<AbstractXYDataVisualizationRenderer *>(renderer.get());
    if (!xy)
      throw std::runtime_error("Non-XY renderer in XY layout");
    auto xRange = xy->getXRange();
    auto yRange = xy->getYRange();
    if (xRange && yRange) {
      if (!unifiedX)
        unifiedX = xRange->clone();
      else
        xy->mergeXRange(*unifiedX);
      if (!unifiedY)
        unifiedY = yRange->clone();
      else
        xy->mergeYRange(*unifiedY);
    }
  }

  xAxisRange = unifiedX;
  yAxisRange = unifiedY;
  for (const auto &renderer : renderers) {
    if (auto *xy = dynamic_cast<AbstractXYDataVisualizationRenderer *>(
            renderer.get())) {
      xy->setXAxisRange(xAxisRange);
      xy->setYAxisRange(yAxisRange);
    }
  }
}

const std::vector<std::shared_ptr<AbstractDataVisualization>> &
LayoutXYRenderer::getVisualizations() const {
  return layoutAs<LayoutXY>()->getVisualizations();
}

void LayoutXYRenderer::renderCachedVisualizations() const {
  ensureRendererCacheAligned();
  for (const auto &renderer : getDataVisualizationRenderers())
    renderer->render();
}

std::string LayoutXYRenderer::describeRangeType(
    const std::shared_ptr<AbstractRange> &range) {

  if (!range)
    return "Unknown";

  if (dynamic_cast<class StringRange *>(range.get()))
    return "Discrete";

  if (dynamic_cast<class NumericRange *>(range.get()))
    return "Continuous";

  return "Unknown";
}
