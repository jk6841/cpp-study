#include "skip_leading.h"

#include <ranges>
#include <vector>

std::vector<int> SkipLeading(const std::vector<int>& values) {
  std::vector<int> result;
  for (const int value :
       values | std::views::drop_while([](int v) { return v <= 0; })) {
    result.push_back(value);
  }
  return result;
}
