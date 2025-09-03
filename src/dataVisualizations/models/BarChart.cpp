
// BarChart.cpp
// Implementation stub for BarChart (model-only container)
#include "BarChart.h"
#include "PropertyChanged.h"

BarChart::BarChart() {
  category.onChanged.connect([this](const PropertyChanged &evt) {
    auto cause = std::make_shared<PropertyChanged>(evt);
    notifyPropertyChanged("category", cause);
  });
  response.onChanged.connect([this](const PropertyChanged &evt) {
    auto cause = std::make_shared<PropertyChanged>(evt);
    notifyPropertyChanged("response", cause);
  });
}
