// Abstract base for circular (radial) data visualizations.
#pragma once
#include "AbstractDataVisualizationRenderer.h"

class AbstractCircularDataVisualizationRenderer
    : public AbstractDataVisualizationRenderer {
public:
  virtual ~AbstractCircularDataVisualizationRenderer() = default;
};
