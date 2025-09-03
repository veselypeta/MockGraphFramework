
// LineChartRenderer: prints category/value pairs as lines.
#include "LineChartRenderer.h"

#include <iostream>

#include "DataSet.h"
#include "NumericRange.h"
#include "StringRange.h"

// Preconditions: isValidToRender() must be true.
void LineChartRenderer::render() const {

  std::cout << "Rendering LineChart: ";

  if (!isValidToRender())
    return;

  std::cout << "Category (X-axis) is " << lineChart->category.getColumnName()
            << " and response (Y-axis) is "
            << lineChart->response.getColumnName() << std::endl;

  const auto &xData = getXColumnData();
  const auto &yData = getYColumnData();

  size_t rowCount = getDataSet()->getRowCount();

  if (xData.isString() && yData.isNumeric()) {
    const auto &xValues = xData.asStrings();
    const auto &yValues = yData.asNumbers();

    for (size_t i = 0; i < rowCount; ++i)
      std::cout << "  " << xValues[i] << ": " << yValues[i] << std::endl;

  } else if (xData.isNumeric() && yData.isNumeric()) {
    const auto &xValues = xData.asNumbers();
    const auto &yValues = yData.asNumbers();

    for (size_t i = 0; i < rowCount; ++i)
      std::cout << "  " << xValues[i] << ": " << yValues[i] << std::endl;
  }
}

// X-axis prefers strings; numeric X is adapted via NumericAsStringRange.
std::shared_ptr<AbstractRange> LineChartRenderer::getXRange() const {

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

// Y-axis is numeric; fallback to NumericRange when missing.
std::shared_ptr<AbstractRange> LineChartRenderer::getYRange() const {

  if (!dataSet)
    return std::make_shared<NumericRange>();

  const auto &responseData = getYColumnData();

  if (responseData.isNumeric())
    return responseData.getRange();

  return std::make_shared<NumericRange>();
}

// Validate dataset presence and axis type constraints for line charts.
bool LineChartRenderer::isValidToRender() const {

  if (!dataSet) {
    std::cerr
        << "<Invalid State> Unable to render LineChart, data set required."
        << std::endl;
    return false;
  }

  if (dataSet->getRowCount() == 0) {
    std::cerr << "<Invalid State> Unable to render LineChart, data set must "
                 "contain data values."
              << std::endl;
    return false;
  }

  const auto &categoryColumnData = getXColumnData();
  const auto &responseColumnData = getYColumnData();

  if (categoryColumnData.isInvalid()) {
    std::cerr << "<Invalid State> Unable to render LineChart, category column "
                 "binding invalid."
              << std::endl;
    return false;
  }

  if (!responseColumnData.isNumeric()) {
    std::cerr << "<Invalid State> Unable to render LineChart, response "
                 "(numeric) column binding invalid."
              << std::endl;
    return false;
  }

  auto xAxisRange = getXAxisRange();
  auto yAxisRange = getYAxisRange();

  if (!xAxisRange || dynamic_cast<StringRange *>(xAxisRange.get()) == nullptr) {
    std::cerr << "<Invalid State> Unable to render LineChart, X Axis must be "
                 "categorical (string)."
              << std::endl;
    return false;
  }

  if (!yAxisRange ||
      dynamic_cast<NumericRange *>(yAxisRange.get()) == nullptr) {
    std::cerr << "<Invalid State> Unable to render LineChart, Y Axis must be "
                 "continuous (numeric)."
              << std::endl;
    return false;
  }

  return true;
}

const ColumnData &LineChartRenderer::getXColumnData() const {
  return getColumnData(lineChart->category);
}

const ColumnData &LineChartRenderer::getYColumnData() const {
  return getColumnData(lineChart->response);
}
