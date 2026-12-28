#include "check_clamp.h"

#include <vector>

bool CheckClamp(ClampFunction clamp) {
  const std::vector<std::vector<int>> cases{
      {5, 0, 10, 5},   {0, 0, 10, 0},    {10, 0, 10, 10}, {-1, 0, 10, 0},
      {11, 0, 10, 10}, {-50, 0, 10, 0},  {50, 0, 10, 10}, {0, -5, 5, 0},
      {-3, -5, 5, -3}, {-9, -5, -2, -5}, {0, -5, -2, -2}, {7, 3, 3, 3},
      {1, 3, 3, 3},    {0, 3, 9, 3}};
  for (const std::vector<int>& test : cases) {
    if (clamp(test[0], test[1], test[2]) != test[3]) {
      return false;
    }
  }
  return true;
}
