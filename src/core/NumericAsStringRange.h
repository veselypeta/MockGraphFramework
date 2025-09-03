
// NumericAsStringRange
// Treats numeric values as canonicalized strings (for categorical axes).
// Rationale:
// - Some visualizations (e.g., bar charts with numeric categories) need discrete buckets
//   even when the source data is numeric.
// Canonicalization:
// - Trims trailing zeros and the trailing decimal point for clean labels.
#pragma once
#include <string>

#include "StringRange.h"

class ColumnData; // fwd

class NumericAsStringRange : public StringRange {
public:
  NumericAsStringRange() = default;
  std::shared_ptr<AbstractRange> clone() const override;
  void mergeRange(const ColumnData &column);
  void mergeValue(double value);

private:
  static std::string canonicalize(double v);
};
