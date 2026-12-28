#include "count_unique.h"

#include <set>
#include <vector>

int CountUnique(const std::vector<int>& values) {
  const std::set<int> unique(values.begin(), values.end());
  return static_cast<int>(unique.size());
}
