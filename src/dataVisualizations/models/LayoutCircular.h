
// LayoutCircular
// Concrete layout that aggregates AbstractCircularDataVisualization instances.
#pragma once
#include <memory>
#include <vector>

#include "AbstractLayout.h"
class AbstractCircularDataVisualization;
class AbstractDataVisualization;
class LayoutCircular : public AbstractLayout {
public:
  void
  addVisualization(const std::shared_ptr<AbstractCircularDataVisualization> &v);
  const std::vector<std::shared_ptr<AbstractDataVisualization>> &
  getVisualizations() const override;

private:
  std::vector<std::shared_ptr<AbstractCircularDataVisualization>>
      circularVisualizations;
  std::vector<std::shared_ptr<AbstractDataVisualization>> visualizations;
  std::vector<EventT<PropertyChanged>::ScopedConnection> childConnections;
};
