
// LineChart
// Model for a line chart on an X/Y plane.
// - category: domain (x-axis)
// - response: continuous numeric values (y-axis)
#pragma once
#include "AbstractXYDataVisualization.h"
#include "DataRole.h"
class LineChart : public AbstractXYDataVisualization {
public:
  LineChart();
  const char *modelType() const noexcept override { return "LineChart"; }
  DataRole category;
  DataRole response;
};
