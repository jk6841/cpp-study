#include "fibonacci.h"

constexpr long long Fibonacci(int n) {
  long long current{0};
  long long next{1};
  for (int i{}; i < n; ++i) {
    const long long sum{current + next};
    current = next;
    next = sum;
  }
  return current;
}

static_assert(Fibonacci(10) == 55);

// 아래 function은 고치지 않는다. test는 이것을 부른다.
long long FibonacciForTest(int n) { return Fibonacci(n); }
