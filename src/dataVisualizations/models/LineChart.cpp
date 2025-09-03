
// LineChart.cpp
// Implementation stub for LineChart (no behavior beyond data roles)
#include "LineChart.h"
#include "PropertyChanged.h"

LineChart::LineChart() {
  category.onChanged.connect([this](const PropertyChanged &evt) {
    auto cause = std::make_shared<PropertyChanged>(evt);
    notifyPropertyChanged("category", cause);
  });
  response.onChanged.connect([this](const PropertyChanged &evt) {
    auto cause = std::make_shared<PropertyChanged>(evt);
    notifyPropertyChanged("response", cause);
  });
}
