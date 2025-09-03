
// Graph.cpp
// Holds references to the active layout and dataset.
#include "Graph.h"

#include "AbstractLayout.h"
#include "DataSet.h"
#include "PropertyChanged.h"

void Graph::setLayout(std::shared_ptr<AbstractLayout> l) {
  layout = std::move(l);
  // Reset previous connection; replace with a scoped one for the new layout.
  layoutConnection.disconnect();
  if (layout) {
    // Listen to layout changes and bubble them as Graph changes with cause
    // chain preserved.
    layoutConnection =
        layout->onChanged.connectScoped([this](const PropertyChanged &evt) {
          PropertyChanged bubble{"Graph", "layout",
                                 std::make_shared<PropertyChanged>(evt)};
          onChanged.fire(bubble);
        });
  }
  // Fire that our layout property changed.
  PropertyChanged changed{"Graph", "layout", nullptr};
  onChanged.fire(changed);
}
std::shared_ptr<AbstractLayout> Graph::getLayout() const { return layout; }

void Graph::setDataSet(std::shared_ptr<DataSet> d) { dataSet = std::move(d); }

std::shared_ptr<DataSet> Graph::getDataSet() const { return dataSet; }
