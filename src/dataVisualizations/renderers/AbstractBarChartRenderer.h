
// Base renderer for BarChart models: enforces X as categorical and Y as numeric.
#pragma once
#include "AbstractXYDataVisualizationRenderer.h"
#include "BarChart.h"
#include "NumericAsStringRange.h"

class AbstractBarChartRenderer : public AbstractXYDataVisualizationRenderer {
public:
  // Construct with immutable BarChart model.
  explicit AbstractBarChartRenderer(std::shared_ptr<const BarChart> b)
      : barChart(std::move(b)) {}
  // Baseline value (e.g., origin) always included in Y axis range for bar
  // charts.
  static constexpr double BASELINE_VALUE = 0.0;
  // Axis ranges derived from bound dataset columns.
  std::shared_ptr<AbstractRange> getXRange() const override;
  std::shared_ptr<AbstractRange> getYRange() const override;

protected:
  // Validate dataset presence and that axis/ranges/types are consistent with
  // bar charts.
  bool isValidToRender() const override;
  const ColumnData &getXColumnData() const override;
  const ColumnData &getYColumnData() const override;
  std::shared_ptr<const BarChart> barChart;
};
