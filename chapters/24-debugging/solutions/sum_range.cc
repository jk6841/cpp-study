#include "sum_range.h"

int SumRange(int first, int last) {
  int sum{};
  for (int i{first}; i <= last; ++i) {
    sum += i;
  }
  return sum;
}
