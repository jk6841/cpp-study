#include "make_sum.h"

std::unique_ptr<int> MakeSum(const std::vector<int>& numbers) {
  if (numbers.empty()) {
    return nullptr;
  }
  auto sum{std::make_unique<int>(0)};
  for (const int number : numbers) {
    *sum += number;
  }
  return sum;
}
