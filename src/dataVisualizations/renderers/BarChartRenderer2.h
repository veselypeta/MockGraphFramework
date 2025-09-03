
// Simple bar chart renderer variant 2: prints header with column names.
#pragma once
#include "AbstractBarChartRenderer.h"

class BarChartRenderer2 : public AbstractBarChartRenderer {
public:
  // Construct with BarChart model.
  explicit BarChartRenderer2(std::shared_ptr<const BarChart> b)
      : AbstractBarChartRenderer(std::move(b)) {}
  // Render to stdout.
  void render() const override;
};
