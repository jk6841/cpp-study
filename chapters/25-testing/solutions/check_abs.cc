#include "check_abs.h"

#include <vector>

bool CheckAbs(AbsFunction abs_function) {
  const std::vector<std::vector<int>> cases{
      {0, 0}, {1, 1}, {-1, 1}, {5, 5}, {-5, 5}, {1000, 1000}, {-1000, 1000}};
  for (const std::vector<int>& test : cases) {
    if (abs_function(test[0]) != test[1]) {
      return false;
    }
  }
  return true;
}
