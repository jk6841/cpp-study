#include "remove_odds.h"

#include <vector>

void RemoveOdds(std::vector<int>& values) {
  std::erase_if(values, [](int value) { return value % 2 != 0; });
}
