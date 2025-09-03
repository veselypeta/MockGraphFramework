
// StringRange.cpp
// Implements categorical value accumulation using an unordered_set.
// getValues() produces an arbitrary order; callers should sort if stable order is required.
#include "StringRange.h"

#include "ColumnData.h"

StringRange::StringRange() { reset(); }

void StringRange::reset() { values.clear(); }

std::shared_ptr<AbstractRange> StringRange::clone() const {
  return std::make_shared<StringRange>(*this);
}

void StringRange::mergeValue(const std::string &value) { values.insert(value); }

void StringRange::mergeRange(const std::vector<std::string> &strings) {
  for (const auto &str : strings)
    values.insert(str);
}

void StringRange::mergeRange(const StringRange &other) {
  values.insert(other.values.begin(), other.values.end());
}

void StringRange::mergeRange(const ColumnData &column) {
  if (column.isString())
    mergeRange(column.asStrings());
}

size_t StringRange::size() const { return values.size(); }

std::vector<std::string> StringRange::getValues() const {
  return {values.begin(), values.end()};
}
