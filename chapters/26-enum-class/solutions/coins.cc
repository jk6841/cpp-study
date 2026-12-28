#include "coins.h"

#include <vector>

int TotalValue(const std::vector<Coin>& coins) {
  int total{};
  for (const Coin coin : coins) {
    total += static_cast<int>(coin);
  }
  return total;
}
