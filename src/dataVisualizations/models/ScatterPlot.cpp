
// ScatterPlot.cpp
// Implementation stub for ScatterPlot (pure model)
#include "ScatterPlot.h"
#include "PropertyChanged.h"

ScatterPlot::ScatterPlot() {
  x.onChanged.connect([this](const PropertyChanged &evt) {
    auto cause = std::make_shared<PropertyChanged>(evt);
    notifyPropertyChanged("x", cause);
  });
  y.onChanged.connect([this](const PropertyChanged &evt) {
    auto cause = std::make_shared<PropertyChanged>(evt);
    notifyPropertyChanged("y", cause);
  });
}
