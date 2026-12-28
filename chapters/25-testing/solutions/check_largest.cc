#include "check_largest.h"

#include <cstddef>
#include <vector>

bool CheckLargest(LargestFunction largest) {
  const std::vector<std::vector<int>> inputs{
      {},           {5},          {-5},         {1, 2, 3},
      {3, 2, 1},    {1, 3, 2},    {-3, -1, -2}, {4, 4},
      {-500, -400}, {9, 1, 5, 2}, {2, 9, 1, 5}, {1, 2, 9, 3, 4},
      {-1000},      {-10, 3}};
  const std::vector<int> expected{0, 5,    -5, 3, 3, 3,     -1,
                                  4, -400, 9,  9, 9, -1000, 3};
  for (std::size_t i{}; i < inputs.size(); ++i) {
    if (largest(inputs[i]) != expected[i]) {
      return false;
    }
  }
  return true;
}
