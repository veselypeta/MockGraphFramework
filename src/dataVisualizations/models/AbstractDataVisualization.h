// AbstractDataVisualization
// Root abstract base for all visualization models (XY, circular, etc.).
#pragma once
#include "AbstractModel.h"
class AbstractDataVisualization : public AbstractModel {
public:
  ~AbstractDataVisualization() override = default;
  const char *modelType() const noexcept override {
    return "AbstractDataVisualization";
  }
};
