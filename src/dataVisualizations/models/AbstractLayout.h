
// AbstractLayout
// Abstract base representing a container of visualizations with a specific arrangement.
#pragma once
#include <memory>
#include <vector>

#include "AbstractModel.h"

class AbstractDataVisualization;
class AbstractLayout : public AbstractModel {
public:
  ~AbstractLayout() override = default;
  const char *modelType() const noexcept override { return "AbstractLayout"; }
  virtual const std::vector<std::shared_ptr<AbstractDataVisualization>> &
  getVisualizations() const = 0;
};
