
// PieChart.cpp
// Implementation stub for PieChart (data roles only)
#include "PieChart.h"
#include "PropertyChanged.h"

PieChart::PieChart() {
  category.onChanged.connect([this](const PropertyChanged &evt) {
    auto cause = std::make_shared<PropertyChanged>(evt);
    notifyPropertyChanged("category", cause);
  });
  response.onChanged.connect([this](const PropertyChanged &evt) {
    auto cause = std::make_shared<PropertyChanged>(evt);
    notifyPropertyChanged("response", cause);
  });
}
