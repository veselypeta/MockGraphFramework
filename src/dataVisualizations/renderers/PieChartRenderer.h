
// Renderer for pie charts: expects categorical category and numeric response.
#pragma once
#include "AbstractCircularDataVisualizationRenderer.h"
#include "PieChart.h"

class PieChartRenderer : public AbstractCircularDataVisualizationRenderer {
public:
  // Construct with immutable PieChart model.
  explicit PieChartRenderer(std::shared_ptr<const PieChart> p)
      : pieChart(std::move(p)) {}
  // Render to stdout.
  void render() const override;

protected:
  // Validate dataset and role types for pie rendering.
  bool isValidToRender() const override;

private:
  std::shared_ptr<const PieChart> pieChart;
};
