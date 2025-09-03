
// NumericRange.cpp
// Implements min/max accumulation and optional override logic.
// Invariants:
// - When isEmpty is true and no overrides are set, getRange() throws.
// - minValue <= maxValue whenever the range is non-empty.
#include "NumericRange.h"

#include <cmath>
#include <limits>
#include <stdexcept>

#include "ColumnData.h"

NumericRange::NumericRange() { reset(); }

std::shared_ptr<AbstractRange> NumericRange::clone() const {
  return std::make_shared<NumericRange>(*this);
}

void NumericRange::reset() {
  minOverride.reset();
  maxOverride.reset();
  minValue = std::numeric_limits<double>::max();
  maxValue = std::numeric_limits<double>::lowest();
  isEmpty = true;
}

void NumericRange::setMinOverride(double value) { minOverride = value; }

void NumericRange::setMaxOverride(double value) { maxOverride = value; }

void NumericRange::mergeValue(double value) {
  if (!std::isfinite(value))
    return;
  if (isEmpty) {
    minValue = maxValue = value;
    isEmpty = false;
  } else {
    if (value < minValue)
      minValue = value;
    if (value > maxValue)
      maxValue = value;
  }
}

void NumericRange::mergeRange(const NumericRange &other) {
  auto [minOpt, maxOpt] = other.safeRange();
  if (minOpt && maxOpt) {
    mergeValue(*minOpt);
    mergeValue(*maxOpt);
  }
}

void NumericRange::mergeRange(const ColumnData &column) {
  if (column.isNumeric())
    for (double value : column.asNumbers())
      mergeValue(value);
}

std::pair<double, double> NumericRange::getRange() const {
  if (isEmpty && !minOverride && !maxOverride)
    throw std::runtime_error("No range specified.");
  double minRange = getMin();
  double maxRange = getMax();
  if (minRange > maxRange)
    throw std::runtime_error("Invalid range: min>max");
  return {minRange, maxRange};
}

std::pair<std::optional<double>, std::optional<double>>
NumericRange::safeRange() const {
  if (isEmpty && !minOverride && !maxOverride)
    return {std::nullopt, std::nullopt};
  double minRange = getMin();
  double maxRange = getMax();
  if (minRange > maxRange)
    return {std::nullopt, std::nullopt};
  return {minRange, maxRange};
}

double NumericRange::getMin() const { return minOverride.value_or(minValue); }

double NumericRange::getMax() const { return maxOverride.value_or(maxValue); }
