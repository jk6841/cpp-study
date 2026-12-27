#include "reversed_doubles.h"

#include <ranges>
#include <vector>

std::vector<int> ReversedDoubles(const std::vector<int>& values) {
  std::vector<int> result;
  for (const int value :
       values | std::views::reverse |
           std::views::transform([](int v) { return v * 2; })) {
    result.push_back(value);
  }
  return result;
}
