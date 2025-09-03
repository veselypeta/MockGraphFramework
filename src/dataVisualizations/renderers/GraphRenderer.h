
// Facade that chooses a concrete layout renderer and runs the rendering pipeline for a Graph.
#pragma once
#include "AbstractViewRenderer.h"
#include <memory>

class Graph;
class GraphRenderer : public AbstractViewRenderer {
public:
  // Construct with graph model.
  explicit GraphRenderer(std::shared_ptr<Graph> g);
  // Render the graph via an appropriate layout renderer.
  void render() const override;

private:
  std::shared_ptr<Graph> graph;
};
