
// ScatterPlot
// Model for a scatter plot on an X/Y plane.
// - x: independent variable
// - y: dependent variable
#pragma once
#include "AbstractXYDataVisualization.h"
#include "DataRole.h"
class ScatterPlot : public AbstractXYDataVisualization {
public:
  ScatterPlot();
  const char *modelType() const noexcept override { return "ScatterPlot"; }
  DataRole x;
  DataRole y;
};
