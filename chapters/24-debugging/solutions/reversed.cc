#include "reversed.h"

#include <cstddef>
#include <vector>

std::vector<int> Reversed(const std::vector<int>& values) {
  std::vector<int> result;
  for (std::size_t i{values.size()}; i > 0; --i) {
    result.push_back(values[i - 1]);
  }
  return result;
}
