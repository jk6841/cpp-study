#include "fibonacci.h"

Generator<int> Fibonacci() {
  int current{0};
  int next{1};
  while (true) {
    co_yield current;
    const int sum{current + next};
    current = next;
    next = sum;
  }
}
