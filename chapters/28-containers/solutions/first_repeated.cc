#include "first_repeated.h"

#include <optional>
#include <unordered_set>
#include <vector>

std::optional<int> FirstRepeated(const std::vector<int>& values) {
  std::unordered_set<int> seen;
  for (const int value : values) {
    if (!seen.insert(value).second) {
      return value;
    }
  }
  return std::nullopt;
}
