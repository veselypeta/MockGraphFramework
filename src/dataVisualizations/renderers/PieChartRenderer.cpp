
// PieChartRenderer: emits a single summary line with category and response columns.
#include "PieChartRenderer.h"

#include <iostream>

#include "DataSet.h"

// Preconditions: isValidToRender() must be true.
void PieChartRenderer::render() const {

  std::cout << "Rendering PieChart: ";

  if (!isValidToRender())
    return;

  std::cout << "Category is " << pieChart->category.getColumnName()
            << " and response is " << pieChart->response.getColumnName()
            << std::endl;

  const auto &categoryColumnData = getColumnData(pieChart->category);
  const auto &responseColumnData = getColumnData(pieChart->response);
  const size_t rowCount = getDataSet()->getRowCount();

  // Primary expected case: categories are strings; responses numeric values.
  if (categoryColumnData.isString() && responseColumnData.isNumeric()) {
    const auto &categories = categoryColumnData.asStrings();
    const auto &responses = responseColumnData.asNumbers();
    for (size_t i = 0; i < rowCount; ++i)
      std::cout << "  " << categories[i] << ": " << responses[i] << std::endl;
    return;
  }

  // Fallback: both numeric (treat numeric category as an index or value label).
  if (categoryColumnData.isNumeric() && responseColumnData.isNumeric()) {
    const auto &categories = categoryColumnData.asNumbers();
    const auto &responses = responseColumnData.asNumbers();
    for (size_t i = 0; i < rowCount; ++i)
      std::cout << "  " << categories[i] << ": " << responses[i] << std::endl;
    return;
  }

  // Unexpected combinations (validated earlier, but guard defensively).
  std::cout << "  <No printable slice breakdown for category/response type "
               "combination>"
            << std::endl;
}

// Validate dataset presence and data-role typing for pie charts.
bool PieChartRenderer::isValidToRender() const {

  if (!dataSet) {
    std::cerr << "<Invalid State> Unable to render PieChart, data set required."
              << std::endl;
    return false;
  }

  if (dataSet->getRowCount() == 0) {
    std::cerr << "<Invalid State> Unable to render PieChart, data set must "
                 "contain data values."
              << std::endl;
    return false;
  }

  const auto &categoryColumnData = getColumnData(pieChart->category);
  const auto &responseColumnData = getColumnData(pieChart->response);

  if (categoryColumnData.isInvalid()) {
    std::cerr << "<Invalid State> Unable to render PieChart, category column "
                 "binding invalid."
              << std::endl;
    return false;
  }

  if (!responseColumnData.isNumeric()) {
    std::cerr << "<Invalid State> Unable to render PieChart, response "
                 "(numeric) column binding invalid."
              << std::endl;
    return false;
  }
  return true;
}
