#pragma once
#include <memory>
#include <string>

// PropertyChanged
// Describes a change to a property on a model object and optionally references the causing event.
// - sourceType: lightweight type identifier (e.g., BarChart, DataRole)
// - propertyName: the property that changed at this level (e.g., "category")
// - cause: pointer to the previous PropertyChanged in the bubble chain (e.g., DataRole "name")
//   The chain enables consumers to determine the root cause of a change by following cause links.
struct PropertyChanged {
  std::string sourceType;
  std::string propertyName;
  std::shared_ptr<PropertyChanged> cause; // may be null
};
