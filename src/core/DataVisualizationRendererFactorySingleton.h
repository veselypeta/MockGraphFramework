
// DataVisualizationRendererFactorySingleton
// Global access point for selecting which renderer factory family is active.
// Usage:
// - getInstance() returns a process-wide singleton.
// - setFactory() swaps the active implementation (e.g., Factory1 vs Factory2).
// Lifetime:
// - The singleton owns the factory via unique_ptr and constructs a default in
// Impl.
#pragma once
#include <memory>

#include "DataVisualizationRendererFactory.h"
class DataVisualizationRendererFactorySingleton {
public:
  static DataVisualizationRendererFactorySingleton &getInstance();
  void setFactory(std::unique_ptr<DataVisualizationRendererFactory> f);
  const DataVisualizationRendererFactory &getFactory() const;

private:
  DataVisualizationRendererFactorySingleton();
  ~DataVisualizationRendererFactorySingleton();
  DataVisualizationRendererFactorySingleton(
      const DataVisualizationRendererFactorySingleton &) = delete;
  DataVisualizationRendererFactorySingleton &
  operator=(const DataVisualizationRendererFactorySingleton &) = delete;
  class Impl {
  public:
    std::unique_ptr<DataVisualizationRendererFactory> factory;
    Impl();
  };
  std::unique_ptr<Impl> impl;
};
