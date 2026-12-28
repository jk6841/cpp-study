#include "average.h"

#include <vector>

double Average(const std::vector<int>& values) {
  if (values.empty()) {
    return 0.0;
  }
  int sum{};
  for (const int value : values) {
    sum += value;
  }
  return static_cast<double>(sum) / static_cast<double>(values.size());
}
