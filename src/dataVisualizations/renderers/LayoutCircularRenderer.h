
// Renderer for circular layout: trivial pass-through to render children.
#pragma once
#include "AbstractLayoutRenderer.h"

class LayoutCircularRenderer : public AbstractLayoutRenderer {
public:
  explicit LayoutCircularRenderer(std::shared_ptr<class LayoutCircular> l);
  void render() const override;
  void layoutVisualizations(
      const std::vector<std::shared_ptr<class AbstractDataVisualization>> &)
      override;

protected:
  const std::vector<std::shared_ptr<class AbstractDataVisualization>> &
  getVisualizations() const override;
};
