
// Implementation for common layout-renderer behavior (caching, alignment, orchestration).
#include "AbstractLayoutRenderer.h"

#include <iostream>

#include "AbstractDataVisualization.h"
#include "AbstractLayout.h"
#include "DataSet.h"

AbstractLayoutRenderer::AbstractLayoutRenderer(
    std::shared_ptr<AbstractLayout> l)
    : _layout(std::move(l)) {
  if (!_layout)
    throw std::invalid_argument(
        "AbstractLayoutRenderer requires non-null layout");
}

// Bind dataset and clear caches when changed.
void AbstractLayoutRenderer::setDataSet(std::shared_ptr<const DataSet> ds) {
  if (dataSet != ds) {
    AbstractDataVisualizationRenderer::setDataSet(std::move(ds));
    dataVisualizationRenderers.clear();
    cachedVisualizationKeys.clear();
  }
}

// Ensure ranges across children are prepared, then call concrete layout to
// arrange them.
void AbstractLayoutRenderer::layout() {
  if (!dataSet)
    throw std::runtime_error("No DataSet set");
  const auto &visualizations = getVisualizations();
  if (visualizations.empty()) {
    return;
  }
  ensureRendererCacheAligned();
  layoutVisualizations(visualizations);
}

// Iterate cached child renderers and render each.
void AbstractLayoutRenderer::renderVisualizations(
    const std::vector<std::shared_ptr<AbstractDataVisualization>> &) const {
  if (!dataSet)
    throw std::runtime_error("No DataSet set");
  ensureRendererCacheAligned();
  for (const auto &renderer : getDataVisualizationRenderers())
    renderer->render();
}

// Lazily create child renderers on first use.
const std::vector<std::unique_ptr<AbstractDataVisualizationRenderer>> &
AbstractLayoutRenderer::getDataVisualizationRenderers() const {
  if (dataVisualizationRenderers.empty())
    createDataVisualizationRenderers();
  return dataVisualizationRenderers;
}

// Rebuild renderer cache if underlying visualization pointers have changed.
void AbstractLayoutRenderer::ensureRendererCacheAligned() const {
  const auto &visualizations = getVisualizations();
  if (dataVisualizationRenderers.size() != visualizations.size() ||
      cachedVisualizationKeys.size() != visualizations.size()) {
    createDataVisualizationRenderers();
    return;
  }
  for (size_t i = 0; i < visualizations.size(); ++i) {
    auto currentVisualization = visualizations[i];
    auto cachedVisualization = cachedVisualizationKeys[i].lock();
    if (!cachedVisualization || currentVisualization != cachedVisualization) {
      createDataVisualizationRenderers();
      return;
    }
  }
}

// Basic dataset presence/row-count validation common to layouts.
bool AbstractLayoutRenderer::isValidToRender() const {

  if (!dataSet) {
    std::cerr << "<Invalid State> Unable to render Layout, data set required."
              << std::endl;
    return false;
  }

  if (dataSet->getRowCount() == 0) {
    std::cerr << "<Invalid State> Unable to render Layout, data set must "
                 "contain data values."
              << std::endl;
    return false;
  }

  return true;
}

// Create renderers via factory and cache them keyed by visualization.
void AbstractLayoutRenderer::createDataVisualizationRenderers() const {

  if (!_layout)
    throw std::runtime_error("Null layout");

  if (!dataSet)
    throw std::runtime_error("DataSet not set");

  const auto &factory =
      DataVisualizationRendererFactorySingleton::getInstance().getFactory();

  const auto &visualizations = getVisualizations();

  dataVisualizationRenderers.clear();
  dataVisualizationRenderers.reserve(visualizations.size());

  cachedVisualizationKeys.clear();
  cachedVisualizationKeys.reserve(visualizations.size());

  for (const auto &visualization : visualizations) {
    auto renderer = factory.createRenderer(visualization);
    renderer->setDataSet(dataSet);
    dataVisualizationRenderers.push_back(std::move(renderer));
    cachedVisualizationKeys.push_back(visualization);
  }
}
