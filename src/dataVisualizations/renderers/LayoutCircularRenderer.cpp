
// LayoutCircularRenderer: simple renderer that defers to children.
#include "LayoutCircularRenderer.h"

#include <iostream>

#include "AbstractDataVisualization.h"
#include "LayoutCircular.h"

LayoutCircularRenderer::LayoutCircularRenderer(
    std::shared_ptr<LayoutCircular> l)
    : AbstractLayoutRenderer(std::move(l)) {}

void LayoutCircularRenderer::render() const {
  std::cout << "Rendering LayoutCircular:" << std::endl;
  renderVisualizations(getVisualizations());
}

void LayoutCircularRenderer::layoutVisualizations(
    const std::vector<std::shared_ptr<AbstractDataVisualization>> &) {
  std::cout << "LayoutCircularRenderer: layoutVisualizations() called."
            << std::endl;
}

const std::vector<std::shared_ptr<AbstractDataVisualization>> &
LayoutCircularRenderer::getVisualizations() const {
  return layoutAs<LayoutCircular>()->getVisualizations();
}
