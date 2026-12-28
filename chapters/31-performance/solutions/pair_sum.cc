#include "pair_sum.h"

#include <unordered_set>
#include <vector>

bool HasPairWithSum(const std::vector<int>& values, int target) {
  std::unordered_set<int> seen;
  for (const int value : values) {
    if (seen.contains(target - value)) {
      return true;
    }
    seen.insert(value);
  }
  return false;
}
