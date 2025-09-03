
// LayoutCircular.cpp
// Simple container for circular data visualizations.
#include "LayoutCircular.h"

#include "AbstractCircularDataVisualization.h"
#include "PropertyChanged.h"

void LayoutCircular::addVisualization(
    const std::shared_ptr<AbstractCircularDataVisualization> &v) {

  circularVisualizations.push_back(v);
  visualizations.push_back(v);

  childConnections.push_back(
      v->onChanged.connectScoped([this](const PropertyChanged &evt) {
        PropertyChanged bubble{"LayoutCircular", "visualizations",
                               std::make_shared<PropertyChanged>(evt)};
        onChanged.fire(bubble);
      }));

  PropertyChanged changed{"LayoutCircular", "visualizations", nullptr};
  onChanged.fire(changed);
}
const std::vector<std::shared_ptr<AbstractDataVisualization>> &
LayoutCircular::getVisualizations() const {
  return visualizations;
}
