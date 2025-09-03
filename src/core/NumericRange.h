
// NumericRange
// Tracks numeric min/max with optional overrides and merging helpers.
// Behavior:
// - mergeValue(): Ignores non-finite inputs; expands min/max.
// - mergeRange(NumericRange): Merges other's realized bounds if valid.
// - mergeRange(ColumnData): Accumulates values when the column is numeric.
// - getRange(): Returns {min,max} or throws if empty and no overrides are set.
// - getMin()/getMax(): Apply overrides when present; otherwise use accumulated values.
// Error Modes:
// - getRange() throws if min>max (e.g., incompatible overrides) or no data.
// Notes:
// - After reset(), the range is empty until values are merged or overrides set.
#pragma once
#include <memory>
#include <optional>
#include <utility>

#include "AbstractRange.h"

class ColumnData; // fwd

class NumericRange : public AbstractRange {
public:
  // Construct an empty range; call merge*() or set overrides to define bounds.
  NumericRange();
  std::shared_ptr<AbstractRange> clone() const override;
  void reset() override;
  void setMinOverride(double value);
  void setMaxOverride(double value);
  void mergeValue(double value);
  void mergeRange(const NumericRange &other);
  void mergeRange(const ColumnData &column);
  std::pair<double, double> getRange() const;
  double getMin() const;
  double getMax() const;

private:
  std::pair<std::optional<double>, std::optional<double>> safeRange() const;
  std::optional<double> minOverride;
  std::optional<double> maxOverride;
  double minValue;
  double maxValue;
  bool isEmpty;
};
