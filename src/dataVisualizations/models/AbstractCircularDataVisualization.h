// AbstractCircularDataVisualization
// Base class for polar or circular visualizations (e.g., pie charts).
#pragma once
#include "AbstractDataVisualization.h"
class AbstractCircularDataVisualization : public AbstractDataVisualization {
public:
  const char *modelType() const noexcept override {
    return "AbstractCircularDataVisualization";
  }
};
