#include "sort_descending.h"

#include <algorithm>
#include <functional>
#include <vector>

std::vector<int> SortDescending(const std::vector<int>& values) {
  std::vector<int> result{values};
  std::sort(result.begin(), result.end(), std::greater<>{});
  return result;
}
