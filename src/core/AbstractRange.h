
// AbstractRange
// Polymorphic base for value ranges (numeric, string, etc.).
// Contract:
// - reset(): Return to an empty/initial state; subsequent queries should reflect emptiness.
// - clone(): Return a deep copy preserving dynamic type and current state.
// Notes:
// - Implementations may expose additional merge APIs to accumulate values/ranges.
// - Thread-safety: not guaranteed; external synchronization is required if shared.
#pragma once
#include <memory>

class AbstractRange {
public:
  virtual ~AbstractRange() = default;
  virtual void reset() = 0;
  virtual std::shared_ptr<AbstractRange> clone() const = 0;
};
