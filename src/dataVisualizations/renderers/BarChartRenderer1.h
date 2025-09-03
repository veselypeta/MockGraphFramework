
// Simple bar chart renderer variant 1: prints each category: value line.
#pragma once
#include "AbstractBarChartRenderer.h"

class BarChartRenderer1 : public AbstractBarChartRenderer {
public:
  // Construct with BarChart model.
  explicit BarChartRenderer1(std::shared_ptr<const BarChart> b)
      : AbstractBarChartRenderer(std::move(b)) {}
  // Render to stdout.
  void render() const override;
};
