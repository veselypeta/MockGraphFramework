
// Implementation of ScatterPlotRenderer: prints pairs of X,Y values for each row.
#include "ScatterPlotRenderer.h"

#include <iostream>

#include "DataSet.h"
#include "NumericRange.h"
#include "StringRange.h"

// Render to stdout. Handles combinations of numeric and string columns.
// Preconditions: isValidToRender() must pass.
void ScatterPlotRenderer::render() const {

  std::cout << "Rendering ScatterPlot: ";

  if (!isValidToRender())
    return;

  std::cout << "X (X-axis) is " << scatterPlot->x.getColumnName()
            << " and Y (Y-axis) is " << scatterPlot->y.getColumnName()
            << std::endl;

  const auto &xData = getXColumnData();
  const auto &yData = getYColumnData();

  size_t rowCount = getDataSet()->getRowCount();

  if (xData.isNumeric() && yData.isNumeric()) {
    const auto &xValues = xData.asNumbers();
    const auto &yValues = yData.asNumbers();

    for (size_t i = 0; i < rowCount; ++i)
      std::cout << "  (" << xValues[i] << ", " << yValues[i] << ")"
                << std::endl;

  } else if (xData.isString() && yData.isNumeric()) {
    const auto &xValues = xData.asStrings();
    const auto &yValues = yData.asNumbers();

    for (size_t i = 0; i < rowCount; ++i)
      std::cout << "  (" << xValues[i] << ", " << yValues[i] << ")"
                << std::endl;

  } else if (xData.isString() && yData.isString()) {
    const auto &xValues = xData.asStrings();
    const auto &yValues = yData.asStrings();

    for (size_t i = 0; i < rowCount; ++i)
      std::cout << "  (" << xValues[i] << ", " << yValues[i] << ")"
                << std::endl;

  } else if (xData.isNumeric() && yData.isString()) {
    const auto &xValues = xData.asNumbers();
    const auto &yValues = yData.asStrings();

    for (size_t i = 0; i < rowCount; ++i)
      std::cout << "  (" << xValues[i] << ", " << yValues[i] << ")"
                << std::endl;
  }
}

// Compute X-axis range derived from the X column data.
std::shared_ptr<AbstractRange> ScatterPlotRenderer::getXRange() const {
  if (!dataSet)
    return std::make_shared<NumericRange>();
  const auto &xData = getXColumnData();
  if (!xData.isInvalid())
    return xData.getRange();
  return std::make_shared<NumericRange>();
}

// Compute Y-axis range derived from the Y column data.
std::shared_ptr<AbstractRange> ScatterPlotRenderer::getYRange() const {
  if (!dataSet)
    return std::make_shared<NumericRange>();
  const auto &yData = getYColumnData();
  if (!yData.isInvalid())
    return yData.getRange();
  return std::make_shared<NumericRange>();
}

// Merge into an existing X range, promoting numeric to string range if needed.
bool ScatterPlotRenderer::mergeXRange(AbstractRange &current) const {
  if (auto *destination = dynamic_cast<StringRange *>(&current)) {
    if (getXColumnData().isNumeric()) {
      auto converted = buildNumericAsStringRange(getXColumnData());
      destination->mergeRange(converted);
      return true;
    }
  }
  return AbstractXYDataVisualizationRenderer::mergeXRange(current);
}

// Merge into an existing Y range, promoting numeric to string range if needed.
bool ScatterPlotRenderer::mergeYRange(AbstractRange &current) const {
  if (auto *destination = dynamic_cast<StringRange *>(&current)) {
    if (getYColumnData().isNumeric()) {
      auto converted = buildNumericAsStringRange(getYColumnData());
      destination->mergeRange(converted);
      return true;
    }
  }
  return AbstractXYDataVisualizationRenderer::mergeYRange(current);
}

// Validate dataset presence, non-empty rows, and valid model roles.
bool ScatterPlotRenderer::isValidToRender() const {

  if (!dataSet) {
    std::cerr
        << "<Invalid State> Unable to render ScatterPlot, data set required."
        << std::endl;
    return false;
  }

  if (dataSet->getRowCount() == 0) {
    std::cerr << "<Invalid State> Unable to render ScatterPlot, data set must "
                 "contain data values."
              << std::endl;
    return false;
  }

  const auto &xColumnData = getXColumnData();
  const auto &yColumnData = getYColumnData();

  if (xColumnData.isInvalid()) {
    std::cerr << "<Invalid State> Unable to render ScatterPlot, X column "
                 "binding invalid."
              << std::endl;
    return false;
  }

  if (yColumnData.isInvalid()) {
    std::cerr << "<Invalid State> Unable to render ScatterPlot, Y column "
                 "binding invalid."
              << std::endl;
    return false;
  }

  return true;
}

// Column accessors bound by the model's DataRoles.
const ColumnData &ScatterPlotRenderer::getXColumnData() const {
  return getColumnData(scatterPlot->x);
}

const ColumnData &ScatterPlotRenderer::getYColumnData() const {
  return getColumnData(scatterPlot->y);
}

// Helper: wrap numeric column values in a StringRange-compatible adapter.
NumericAsStringRange
ScatterPlotRenderer::buildNumericAsStringRange(const ColumnData &column) {
  NumericAsStringRange range;
  for (double value : column.asNumbers())
    range.mergeValue(value);
  return range;
}
