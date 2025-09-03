
// Base class for all visualization renderers.
// Provides access to the bound DataSet and role-to-column lookup helpers.
#pragma once
#include <memory>

#include "DataRole.h"
#include "DataSet.h"

class AbstractDataVisualizationRenderer {
public:
  // Polymorphic render entry point implemented by concrete renderers.
  virtual ~AbstractDataVisualizationRenderer() = default;
  virtual void render() const = 0;
  // Bind the dataset used by the renderer.
  virtual void setDataSet(std::shared_ptr<const DataSet> ds) {
    dataSet = std::move(ds);
  }

protected:
  // Access the dataset and fetch a column via a DataRole.
  std::shared_ptr<const DataSet> getDataSet() const { return dataSet; }
  const ColumnData &getColumnData(const DataRole &role) const {
    if (!dataSet) {
      static const ColumnData dummy;
      return dummy;
    }
    return dataSet->getColumn(role);
  }
  // Concrete classes must validate they are ready to render (roles, ranges,
  // data present).
  virtual bool isValidToRender() const = 0;
  std::shared_ptr<const DataSet> dataSet;
};
