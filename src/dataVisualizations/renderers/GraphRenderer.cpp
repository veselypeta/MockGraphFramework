
// GraphRenderer: selects layout renderer (XY or Circular) and executes render flow.
#include "GraphRenderer.h"

#include <iostream>
#include <memory>

#include "AbstractLayoutRenderer.h"
#include "DataSet.h"
#include "Graph.h"
#include "LayoutCircular.h"
#include "LayoutCircularRenderer.h"
#include "LayoutXY.h"
#include "LayoutXYRenderer.h"

GraphRenderer::GraphRenderer(std::shared_ptr<Graph> g) : graph(std::move(g)) {}

void GraphRenderer::render() const {

  std::cout << std::endl
            << std::endl
            << "-=:: Rendering Graph ::=-" << std::endl;

  auto layout = graph->getLayout();

  if (!layout) {
    std::cerr
        << "<Invalid State> No layout assigned to graph. Unable to render."
        << std::endl;
    return;
  }

  auto dataSet = graph->getDataSet();
  if (!dataSet) {
    std::cerr
        << "<Invalid State> No DataSet assigned to graph. Unable to render."
        << std::endl;
    return;
  }

  std::unique_ptr<AbstractLayoutRenderer> layoutRenderer;
  if (auto lxy = std::dynamic_pointer_cast<LayoutXY>(layout))
    layoutRenderer = std::make_unique<LayoutXYRenderer>(lxy);
  else if (auto lc = std::dynamic_pointer_cast<LayoutCircular>(layout))
    layoutRenderer = std::make_unique<LayoutCircularRenderer>(lc);
  else {
    std::cerr << "<Invalid State> Unsupported layout type." << std::endl;
    return;
  }

  try {
    layoutRenderer->setDataSet(dataSet);
    layoutRenderer->layout();
    layoutRenderer->render();
  } catch (const std::exception &ex) {
    std::cerr << "Exception thrown during render: " << ex.what() << std::endl;
  }
}
