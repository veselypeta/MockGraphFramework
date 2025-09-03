
// LayoutXY
// Concrete layout that aggregates AbstractXYDataVisualization instances in an XY arrangement.
#pragma once
#include <memory>
#include <vector>

#include "AbstractLayout.h"
class AbstractXYDataVisualization;
class AbstractDataVisualization;
class LayoutXY : public AbstractLayout {
public:
  void addVisualization(const std::shared_ptr<AbstractXYDataVisualization> &v);
  const std::vector<std::shared_ptr<AbstractDataVisualization>> &
  getVisualizations() const override;

private:
  std::vector<std::shared_ptr<AbstractXYDataVisualization>> xyVisualizations;
  std::vector<std::shared_ptr<AbstractDataVisualization>> visualizations;
  // Maintain connections per child to handle lifetime and prevent duplicates.
  std::vector<EventT<PropertyChanged>::ScopedConnection> childConnections;
};
