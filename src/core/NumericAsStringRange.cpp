
// NumericAsStringRange.cpp
// Converts numeric inputs to canonical strings before merging into StringRange.
// Non-finite numeric inputs are ignored.
#include "NumericAsStringRange.h"

#include <cmath>
#include <memory>
#include <string>

#include "ColumnData.h"

std::shared_ptr<AbstractRange> NumericAsStringRange::clone() const {
  return std::make_shared<NumericAsStringRange>(*this);
}

void NumericAsStringRange::mergeValue(double value) {
  if (!std::isfinite(value))
    return;
  StringRange::mergeValue(canonicalize(value));
}

void NumericAsStringRange::mergeRange(const ColumnData &column) {
  if (column.isString()) {
    StringRange::mergeRange(column);
  } else if (column.isNumeric()) {
    for (double value : column.asNumbers())
      mergeValue(value);
  }
}

std::string NumericAsStringRange::canonicalize(double value) {
  if (value == 0.0)
    return "0";
  std::string str = std::to_string(value);
  auto lastNonZero = str.find_last_not_of('0');
  if (lastNonZero != std::string::npos)
    str.erase(lastNonZero + 1);
  if (!str.empty() && str.back() == '.')
    str.pop_back();
  return str;
}
