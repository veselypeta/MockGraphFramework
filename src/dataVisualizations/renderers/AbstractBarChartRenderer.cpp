
// Implementation helpers for bar-chart axis ranges and validation.
#include "AbstractBarChartRenderer.h"

#include <iostream>

#include "DataSet.h"
#include "NumericRange.h"
#include "StringRange.h"

// X-axis prefers categorical (strings). Numeric X is adapted to string via
// NumericAsStringRange.
std::shared_ptr<AbstractRange> AbstractBarChartRenderer::getXRange() const {
  if (!dataSet)
    return std::make_shared<StringRange>();
  const auto &categoryData = getXColumnData();
  if (categoryData.isString())
    return categoryData.getRange();
  if (categoryData.isNumeric()) {
    auto stringifiedRange = std::make_shared<NumericAsStringRange>();
    stringifiedRange->mergeRange(categoryData);
    return stringifiedRange;
  }
  return std::make_shared<StringRange>();
}

// Y-axis must be numeric; default to NumericRange when missing.
std::shared_ptr<AbstractRange> AbstractBarChartRenderer::getYRange() const {
  if (!dataSet)
    return std::make_shared<NumericRange>();
  const auto &responseData = getYColumnData();
  if (responseData.isNumeric()) {
    auto responseAbstractRange = responseData.getRange();
    if (responseAbstractRange) {
      if (auto *yRange =
              dynamic_cast<NumericRange *>(responseAbstractRange.get())) {
        // Ensure baseline value is incorporated.  Bars begin at their baseline.
        yRange->mergeValue(BASELINE_VALUE);
      }
    }
    return responseAbstractRange;
  }
  return std::make_shared<NumericRange>();
}

// Validate dataset, ranges, and role types for bar rendering.
bool AbstractBarChartRenderer::isValidToRender() const {
  if (!dataSet) {
    std::cerr << "<Invalid State> Unable to render BarChart, data set required."
              << std::endl;
    return false;
  }

  if (dataSet->getRowCount() == 0) {
    std::cerr << "<Invalid State> Unable to render BarChart, data set must "
                 "contain data values."
              << std::endl;
    return false;
  }

  const auto &categoryColumnData = getXColumnData();
  const auto &responseColumnData = getYColumnData();

  if (categoryColumnData.isInvalid()) {
    std::cerr << "<Invalid State> Unable to render BarChart, category column "
                 "binding invalid."
              << std::endl;
    return false;
  }

  if (!responseColumnData.isNumeric()) {
    std::cerr << "<Invalid State> Unable to render BarChart, response "
                 "(numeric) column binding invalid."
              << std::endl;
    return false;
  }

  auto xAxisRange = getXAxisRange();
  auto yAxisRange = getYAxisRange();

  if (!xAxisRange || dynamic_cast<StringRange *>(xAxisRange.get()) == nullptr) {
    std::cerr << "<Invalid State> Unable to render BarChart, X Axis must be "
                 "categorical (string)."
              << std::endl;
    return false;
  }

  if (!yAxisRange ||
      dynamic_cast<NumericRange *>(yAxisRange.get()) == nullptr) {
    std::cerr << "<Invalid State> Unable to render BarChart, Y Axis must be "
                 "continuous (numeric)."
              << std::endl;
    return false;
  }

  return true;
}

const ColumnData &AbstractBarChartRenderer::getXColumnData() const {
  return getColumnData(barChart->category);
}

const ColumnData &AbstractBarChartRenderer::getYColumnData() const {
  return getColumnData(barChart->response);
}
