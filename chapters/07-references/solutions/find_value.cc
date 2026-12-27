#include "find_value.h"

const int* FindValue(const std::vector<int>& numbers, int target) {
  for (const int& number : numbers) {
    if (number == target) {
      return &number;
    }
  }
  return nullptr;
}
