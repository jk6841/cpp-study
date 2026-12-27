#include "first_positives.h"

#include <ranges>
#include <vector>

std::vector<int> FirstPositives(const std::vector<int>& values) {
  std::vector<int> result;
  for (const int value : values | std::views::filter([](int v) {
                           return v > 0;
                         }) | std::views::take(3)) {
    result.push_back(value);
  }
  return result;
}
