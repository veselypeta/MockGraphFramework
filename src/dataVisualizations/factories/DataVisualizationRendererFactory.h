#include <memory>

/*

  DataVisualizationRendererFactory
  Abstract factory for creating an appropriate renderer for a given DataVisualization model.
  - Implementations decide which concrete renderer to return based on the runtime model type.
  - Ownership: returns a std::unique_ptr that the caller owns.
  - Error behavior: Implementations may throw (e.g., std::runtime_error) when provided an unsupported or null model.
  - Thread-safety: Implementations are typically stateless and createRenderer is const; concurrent calls are safe.

*/
#pragma once

class AbstractDataVisualization;
class AbstractDataVisualizationRenderer;
class DataVisualizationRendererFactory {
public:
  virtual ~DataVisualizationRendererFactory() = default;

  // Create an appropriate renderer for the provided model instance.
  // The caller owns the returned unique_ptr. Implementations may throw on
  // unsupported types.
  virtual std::unique_ptr<AbstractDataVisualizationRenderer>
  createRenderer(std::shared_ptr<AbstractDataVisualization> model) const = 0;
};
