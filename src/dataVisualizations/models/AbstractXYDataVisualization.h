// AbstractXYDataVisualization
// Base class for visualizations rendered on an X/Y plane (e.g., bar, line, scatter).
#pragma once
#include "AbstractDataVisualization.h"
class AbstractXYDataVisualization : public AbstractDataVisualization {
public:
  const char *modelType() const noexcept override {
    return "AbstractXYDataVisualization";
  }
};
