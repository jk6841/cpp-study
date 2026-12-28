#include "largest.h"

#include <vector>

int Largest(const std::vector<int>& values) {
  if (values.empty()) {
    return 0;
  }
  int largest{values.front()};
  for (const int value : values) {
    if (value > largest) {
      largest = value;
    }
  }
  return largest;
}
