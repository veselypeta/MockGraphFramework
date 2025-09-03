
// StringRange
// Tracks a unique set of categorical string values; supports merging from columns.
// Behavior:
// - Maintains uniqueness via unordered_set (no ordering guarantees).
// - mergeRange(ColumnData): Adds strings when the column is string-typed.
// - size(): Returns number of unique categorical values.
// - getValues(): Exports current set as a vector (unordered).
// Notes:
// - Complexity: Inserts are average O(1) per value.
#pragma once
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

#include "AbstractRange.h"

class ColumnData; // fwd

class StringRange : public AbstractRange {
public:
  StringRange();
  void reset() override;
  std::shared_ptr<AbstractRange> clone() const override;
  void mergeValue(const std::string &v);
  void mergeRange(const std::vector<std::string> &vs);
  void mergeRange(const StringRange &other);
  void mergeRange(const ColumnData &column);
  size_t size() const;
  std::vector<std::string> getValues() const;

private:
  std::unordered_set<std::string> values;
};
