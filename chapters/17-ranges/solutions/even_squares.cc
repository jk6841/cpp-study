#include "even_squares.h"

#include <ranges>
#include <vector>

std::vector<int> EvenSquares(const std::vector<int>& values) {
  std::vector<int> result;
  for (const int value :
       values | std::views::filter([](int v) { return v % 2 == 0; }) |
           std::views::transform([](int v) { return v * v; })) {
    result.push_back(value);
  }
  return result;
}
