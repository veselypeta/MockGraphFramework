#include <memory>
#include <stdexcept>
#include <type_traits>

/*

  DataVisualizationRendererFactory1
  Factory variant that maps models to the first renderer family (e.g., BarChartRenderer1).
  - Mapping policy: BarChart -> BarChartRenderer1; LineChart -> LineChartRenderer; ScatterPlot -> ScatterPlotRenderer; PieChart -> PieChartRenderer.
  - Error behavior: throws std::runtime_error when given an unsupported model instance.
  - Construction: stateless; safe to reuse across threads.

*/
#pragma once

#include "BarChartRenderer1.h"
#include "DataVisualizationRendererFactory.h"
#include "LineChartRenderer.h"
#include "PieChartRenderer.h"
#include "ScatterPlotRenderer.h"

class DataVisualizationRendererFactory1
    : public DataVisualizationRendererFactory {
public:
  std::unique_ptr<AbstractDataVisualizationRenderer> createRenderer(
      std::shared_ptr<AbstractDataVisualization> model) const override;
};
