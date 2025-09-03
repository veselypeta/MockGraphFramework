
// AbstractModel
// Base interface for all models in the data visualization domain.
// Override modelType() to provide a lightweight runtime identifier.
#pragma once
#include "Event.h"
#include "PropertyChanged.h"
#include <memory>
#include <string>
class AbstractModel {
public:
  virtual ~AbstractModel() = default;

  // Optional identifier hook for logging and debugging.
  virtual const char *modelType() const noexcept { return "AbstractModel"; }

  // Observable change event with payload describing property changes.
  EventT<PropertyChanged> onChanged;

protected:
  // Helper for subclasses to fire a property change with an optional cause
  // chain.
  void notifyPropertyChanged(const std::string &property,
                             std::shared_ptr<PropertyChanged> cause = nullptr) {
    PropertyChanged evt{modelType(), property, std::move(cause)};
    onChanged.fire(evt);
  }
};
