#include "first_negative.h"

#include <algorithm>
#include <iterator>
#include <vector>

int FirstNegative(const std::vector<int>& values) {
  const auto found{std::find_if(values.begin(), values.end(),
                                [](int value) { return value < 0; })};
  if (found == values.end()) {
    return -1;
  }
  return static_cast<int>(std::distance(values.begin(), found));
}
