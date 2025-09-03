
/*

  DataVisualizationRendererFactory2
  Factory variant that maps models to an alternative renderer family (e.g., BarChartRenderer2).
  - Mapping policy: BarChart -> BarChartRenderer2; LineChart -> LineChartRenderer; ScatterPlot -> ScatterPlotRenderer; PieChart -> PieChartRenderer.
  - Error behavior: throws std::runtime_error when given an unsupported model instance.
  - Construction: stateless; safe to reuse across threads.

*/
#pragma once
#include "BarChartRenderer2.h"
#include "DataVisualizationRendererFactory.h"
#include "LineChartRenderer.h"
#include "PieChartRenderer.h"
#include "ScatterPlotRenderer.h"
class DataVisualizationRendererFactory2
    : public DataVisualizationRendererFactory {
public:
  std::unique_ptr<AbstractDataVisualizationRenderer> createRenderer(
      std::shared_ptr<AbstractDataVisualization> model) const override;
};
