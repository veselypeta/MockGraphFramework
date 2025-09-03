
// BarChartRenderer2: prints a single summary line describing the axes.
#include "BarChartRenderer2.h"

#include <cmath>
#include <iomanip>
#include <iostream>

#include "../models/BarChart.h"

void BarChartRenderer2::render() const {

  std::cout << "Rendering BarChart(Part Deux): ";

  if (!isValidToRender())
    return;

  std::cout << "Category (X-axis) is " << barChart->category.getColumnName()
            << " and response (Y-axis) is "
            << barChart->response.getColumnName() << std::endl;

  const auto &category = getXColumnData();
  const auto &response = getYColumnData();

  if (!response.isNumeric())
    return; // Defensive: validation should have caught this.

  size_t rowCount = getDataSet()->getRowCount();

  const auto &responses = response.asNumbers();

  // Determine positive and negative spans (max positive value and absolute of
  // most negative value)
  double mostPositive = 0.0;
  double mostNegative = 0.0; // most negative (minimum) value, <= 0
  for (size_t i = 0; i < rowCount; ++i) {
    double v = responses[i];
    if (v > 0.0 && v > mostPositive)
      mostPositive = v;
    else if (v < 0.0 && v < mostNegative)
      mostNegative = v;
  }
  double positiveSpan = mostPositive; // distance from 0 to max positive
  double negativeSpan =
      -mostNegative; // distance from min negative up to 0 (positive number)

  auto percentFor = [&](double v) -> double {
    if (v > 0.0) {
      if (positiveSpan <= 0.0)
        return 0.0;
      return (v / positiveSpan) * 100.0;
    } else if (v < 0.0) {
      if (negativeSpan <= 0.0)
        return 0.0;
      return (std::abs(v) / negativeSpan) * 100.0;
    }
    return 0.0; // v == 0
  };

  // Configure percentage formatting (one decimal place)
  if (category.isString()) {
    const auto &categories = category.asStrings();
    for (size_t i = 0; i < rowCount; ++i) {
      double pct = percentFor(responses[i]);
      std::cout << "  " << categories[i] << ": " << std::fixed
                << std::setprecision(1) << pct << "%" << std::endl;
    }
  } else if (category.isNumeric()) {
    const auto &categories = category.asNumbers();
    for (size_t i = 0; i < rowCount; ++i) {
      double pct = percentFor(responses[i]);
      std::cout << "  " << categories[i] << ": " << std::fixed
                << std::setprecision(1) << pct << "%" << std::endl;
    }
  }
}
