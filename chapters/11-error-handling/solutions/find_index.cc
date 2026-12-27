#include "find_index.h"

#include <cstddef>

std::optional<int> FindIndex(const std::vector<int>& numbers, int target) {
  for (std::size_t i{}; i < numbers.size(); ++i) {
    if (numbers[i] == target) {
      return static_cast<int>(i);
    }
  }
  return std::nullopt;
}
