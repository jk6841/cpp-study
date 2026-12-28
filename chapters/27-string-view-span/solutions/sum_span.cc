#include "sum_span.h"

#include <span>

int Sum(std::span<const int> values) {
  int total{};
  for (const int value : values) {
    total += value;
  }
  return total;
}
