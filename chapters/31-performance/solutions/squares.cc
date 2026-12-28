#include "squares.h"

#include <cstddef>
#include <vector>

std::vector<int> Squares(int n) {
  std::vector<int> values;
  values.reserve(static_cast<std::size_t>(n));
  for (int i{}; i < n; ++i) {
    values.push_back(i * i);
  }
  return values;
}
