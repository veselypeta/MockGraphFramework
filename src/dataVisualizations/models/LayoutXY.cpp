
// LayoutXY.cpp
// Simple container for XY data visualizations.
#include "LayoutXY.h"

#include "AbstractXYDataVisualization.h"
#include "PropertyChanged.h"

void LayoutXY::addVisualization(
    const std::shared_ptr<AbstractXYDataVisualization> &v) {

  xyVisualizations.push_back(v);
  visualizations.push_back(v);

  // Listen to child changes and bubble up as layout changes.
  childConnections.push_back(
      v->onChanged.connectScoped([this](const PropertyChanged &evt) {
        PropertyChanged bubble{"LayoutXY", "visualizations",
                               std::make_shared<PropertyChanged>(evt)};
        onChanged.fire(bubble);
      }));

  // Fire that the visualizations collection changed.
  PropertyChanged changed{"LayoutXY", "visualizations", nullptr};

  onChanged.fire(changed);
}
const std::vector<std::shared_ptr<AbstractDataVisualization>> &
LayoutXY::getVisualizations() const {
  return visualizations;
}
