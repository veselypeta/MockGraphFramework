// AbstractViewRenderer
// Base class for top-level view renderers (e.g., GraphRenderer) that orchestrate
// rendering using one or more model/renderers under the hood.
#pragma once

class AbstractViewRenderer {
public:
  virtual ~AbstractViewRenderer() = default;
  // Entry point to render the view. Implementations should be exception-safe
  // at their call sites and can log/report issues as appropriate.
  virtual void render() const = 0;
};
