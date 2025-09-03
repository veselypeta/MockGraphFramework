
// ScatterPlotRenderer: concrete renderer for the ScatterPlot model.
//
// Responsibilities:
// - Validate inputs (dataset present, roles valid).
// - Render (to std::cout) pairs of X and Y values for each row.
// - Provide/merge axis ranges for layout scaling.
//
// Notes:
// - Supports numeric<->numeric and string<->numeric combinations.
// - Numeric values can be projected into a StringRange via NumericAsStringRange when merging.
#pragma once
#include "AbstractXYDataVisualizationRenderer.h"
#include "NumericAsStringRange.h"
#include "ScatterPlot.h"

class ScatterPlotRenderer : public AbstractXYDataVisualizationRenderer {
public:
  // Construct with immutable ScatterPlot model instance.
  explicit ScatterPlotRenderer(std::shared_ptr<const ScatterPlot> s)
      : scatterPlot(std::move(s)) {}

  // Print the scatter plot to the output stream (stdout).
  void render() const override;

  // Report the X-axis range based on the bound dataset column.
  std::shared_ptr<AbstractRange> getXRange() const override;

  // Report the Y-axis range based on the bound dataset column.
  std::shared_ptr<AbstractRange> getYRange() const override;

  // Attempt to merge the current X range into 'current'; returns true if
  // handled here.
  bool mergeXRange(AbstractRange &current) const override;

  // Attempt to merge the current Y range into 'current'; returns true if
  // handled here.
  bool mergeYRange(AbstractRange &current) const override;

protected:
  // Validate model and dataset readiness for rendering.
  bool isValidToRender() const override;

  // Accessors for underlying dataset columns bound by the model's DataRoles.
  const ColumnData &getXColumnData() const override;
  const ColumnData &getYColumnData() const override;

private:
  // Bound model (category: x, response: y).
  std::shared_ptr<const ScatterPlot> scatterPlot;

  // Helper to convert numeric columns to a StringRange wrapper used by
  // string-based axes.
  static NumericAsStringRange
  buildNumericAsStringRange(const ColumnData &column);
};
