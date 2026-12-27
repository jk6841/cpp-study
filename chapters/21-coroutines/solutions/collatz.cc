#include "collatz.h"

Generator<int> Collatz(int start) {
  co_yield start;
  while (start != 1) {
    start = start % 2 == 0 ? start / 2 : start * 3 + 1;
    co_yield start;
  }
}
