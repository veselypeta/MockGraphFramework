
// Renderer for line charts: X categorical (string) projected to string if numeric, Y numeric.
#pragma once
#include "AbstractXYDataVisualizationRenderer.h"
#include "LineChart.h"
#include "NumericAsStringRange.h"

class LineChartRenderer : public AbstractXYDataVisualizationRenderer {
public:
  // Construct with immutable LineChart model.
  explicit LineChartRenderer(std::shared_ptr<const LineChart> l)
      : lineChart(std::move(l)) {}
  // Render to stdout.
  void render() const override;
  // Axis ranges derived from bound dataset columns.
  std::shared_ptr<AbstractRange> getXRange() const override;
  std::shared_ptr<AbstractRange> getYRange() const override;

protected:
  bool isValidToRender() const override;
  const ColumnData &getXColumnData() const override;
  const ColumnData &getYColumnData() const override;

private:
  std::shared_ptr<const LineChart> lineChart;
};
