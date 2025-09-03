
// Graph
// Top-level model that binds a Layout with a DataSet.
#pragma once
#include "AbstractModel.h"
#include "Event.h"
#include "PropertyChanged.h"
#include <memory>
class AbstractLayout;
class DataSet;
class Graph : public AbstractModel {
public:
  const char *modelType() const noexcept override { return "Graph"; }

  void setLayout(std::shared_ptr<AbstractLayout> layout);
  std::shared_ptr<AbstractLayout> getLayout() const;
  void setDataSet(std::shared_ptr<DataSet> dataSet);
  std::shared_ptr<DataSet> getDataSet() const;

private:
  // Manage the subscription to the current layout's events.
  EventT<PropertyChanged>::ScopedConnection layoutConnection;

private:
  std::shared_ptr<AbstractLayout> layout;
  std::shared_ptr<DataSet> dataSet;
};
