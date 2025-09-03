
// BarChart
// Model for a bar chart on an X/Y plane.
// - category: typically labels (x-axis)
// - response: numeric values (bar heights)
#pragma once
#include "AbstractXYDataVisualization.h"
#include "DataRole.h"
class BarChart : public AbstractXYDataVisualization {
public:
  BarChart();
  const char *modelType() const noexcept override { return "BarChart"; }
  DataRole category;
  DataRole response;
};
