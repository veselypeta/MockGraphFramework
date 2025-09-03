
// DataVisualizationRendererFactorySingleton.cpp
// Manages a single active DataVisualizationRendererFactory implementation.
// Default Policy:
// - On first access, constructs Factory1; clients may replace it at runtime.
#include "DataVisualizationRendererFactorySingleton.h"

// Default to the first renderer factory family at startup.
#include "DataVisualizationRendererFactory1.h"

DataVisualizationRendererFactorySingleton &
DataVisualizationRendererFactorySingleton::getInstance() {
  static DataVisualizationRendererFactorySingleton instance;
  return instance;
}

void DataVisualizationRendererFactorySingleton::setFactory(
    std::unique_ptr<DataVisualizationRendererFactory> factoryPtr) {
  impl->factory = std::move(factoryPtr);
}

const DataVisualizationRendererFactory &
DataVisualizationRendererFactorySingleton::getFactory() const {
  return *impl->factory;
}

DataVisualizationRendererFactorySingleton::
    DataVisualizationRendererFactorySingleton()
    : impl(std::make_unique<Impl>()) {}

DataVisualizationRendererFactorySingleton::
    ~DataVisualizationRendererFactorySingleton() = default;

DataVisualizationRendererFactorySingleton::Impl::Impl() {
  factory = std::make_unique<DataVisualizationRendererFactory1>();
}
