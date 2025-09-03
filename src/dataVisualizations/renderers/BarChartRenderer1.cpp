
// BarChartRenderer1: prints category/value pairs, supporting string or numeric categories.
#include "BarChartRenderer1.h"

#include <iostream>

#include "DataSet.h"

// Preconditions: isValidToRender() must be true.
void BarChartRenderer1::render() const {

  std::cout << "Rendering BarChart: ";

  if (!isValidToRender())
    return;

  std::cout << "Category (X-axis) is " << barChart->category.getColumnName()
            << " and response (Y-axis) is "
            << barChart->response.getColumnName() << std::endl;

  const auto &category = getXColumnData();
  const auto &response = getYColumnData();

  size_t rowCount = getDataSet()->getRowCount();

  if (category.isString() && response.isNumeric()) {
    const auto &categories = category.asStrings();
    const auto &responses = response.asNumbers();

    for (size_t i = 0; i < rowCount; ++i)
      std::cout << "  " << categories[i] << ": " << responses[i] << std::endl;

  } else if (category.isNumeric() && response.isNumeric()) {
    const auto &categories = category.asNumbers();
    const auto &responses = response.asNumbers();

    for (size_t i = 0; i < rowCount; ++i)
      std::cout << "  " << categories[i] << ": " << responses[i] << std::endl;
  }
}
