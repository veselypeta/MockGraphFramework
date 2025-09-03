
// PieChart
// Model for a pie chart rendered in a circular layout.
// - category: slice labels
// - response: numerical value per slice
#pragma once
#include "AbstractCircularDataVisualization.h"
#include "DataRole.h"
class PieChart : public AbstractCircularDataVisualization {
public:
  PieChart();
  const char *modelType() const noexcept override { return "PieChart"; }
  DataRole category;
  DataRole response;
};
