
// Abstract base for XY (two-axis) data visualizations.
// Supplies helpers for axis ranges and merging like-typed ranges.
#pragma once
#include <memory>
#include <type_traits>

#include "AbstractDataVisualizationRenderer.h"
#include "AbstractRange.h"
#include "NumericRange.h"
#include "StringRange.h"

enum class AxisType { Numeric, Categorical };

class AbstractXYDataVisualizationRenderer
    : public AbstractDataVisualizationRenderer {
public:
  // X/Y ranges for the visualization; concrete renderers must implement
  // producers.
  virtual ~AbstractXYDataVisualizationRenderer() = default;
  virtual std::shared_ptr<AbstractRange> getXRange() const = 0;
  virtual std::shared_ptr<AbstractRange> getYRange() const = 0;
  // Merge helpers that attempt to combine ranges when their concrete types
  // match.
  virtual bool mergeXRange(AbstractRange &currentRange) const {
    auto src = getXRange();
    if (!src)
      return false;
    if (mergeIfSameType<NumericRange>(*src, currentRange))
      return true;
    if (mergeIfSameType<StringRange>(*src, currentRange))
      return true;
    return false;
  }
  virtual bool mergeYRange(AbstractRange &currentRange) const {
    auto src = getYRange();
    if (!src)
      return false;
    if (mergeIfSameType<NumericRange>(*src, currentRange))
      return true;
    if (mergeIfSameType<StringRange>(*src, currentRange))
      return true;
    return false;
  }
  AxisType inferAxisType(const ColumnData &c) const {
    return c.isNumeric() ? AxisType::Numeric : AxisType::Categorical;
  }
  std::shared_ptr<AbstractRange> getXAxisRange() const { return xAxis; }
  std::shared_ptr<AbstractRange> getYAxisRange() const { return yAxis; }
  void setXAxisRange(const std::shared_ptr<AbstractRange> &r) { xAxis = r; }
  void setYAxisRange(const std::shared_ptr<AbstractRange> &r) { yAxis = r; }

protected:
  // Concrete classes expose which columns they bind to for X and Y roles.
  virtual const ColumnData &getXColumnData() const = 0;
  virtual const ColumnData &getYColumnData() const = 0;

private:
  template <class R>
  static bool mergeIfSameType(const AbstractRange &from, AbstractRange &into) {
    if (auto *dst = dynamic_cast<R *>(&into)) {
      if (auto *src = dynamic_cast<const R *>(&from)) {
        dst->mergeRange(*src);
        return true;
      }
    }
    return false;
  }
  std::shared_ptr<AbstractRange> xAxis;
  std::shared_ptr<AbstractRange> yAxis;
};
