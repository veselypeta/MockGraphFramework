
// DataVisualizationRendererFactory1.cpp
// Creates renderers from the first renderer family (BarChartRenderer1, etc.).
#include "DataVisualizationRendererFactory1.h"

#include <memory>

#include "AbstractDataVisualization.h"
#include "BarChart.h"
#include "LineChart.h"
#include "PieChart.h"
#include "ScatterPlot.h"

// Returns a renderer corresponding to the runtime model type; throws if
// unsupported.
std::unique_ptr<AbstractDataVisualizationRenderer>
DataVisualizationRendererFactory1::createRenderer(
    std::shared_ptr<AbstractDataVisualization> model) const {
  if (auto b = std::dynamic_pointer_cast<BarChart>(model))
    return std::make_unique<BarChartRenderer1>(b);
  if (auto l = std::dynamic_pointer_cast<LineChart>(model))
    return std::make_unique<LineChartRenderer>(l);
  if (auto s = std::dynamic_pointer_cast<ScatterPlot>(model))
    return std::make_unique<ScatterPlotRenderer>(s);
  if (auto p = std::dynamic_pointer_cast<PieChart>(model))
    return std::make_unique<PieChartRenderer>(p);
  throw std::runtime_error("Unsupported AbstractDataVisualization type.");
}
