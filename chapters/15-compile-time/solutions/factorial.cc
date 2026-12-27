#include "factorial.h"

constexpr long long Factorial(int n) {
  long long result{1};
  for (int i{2}; i <= n; ++i) {
    result *= i;
  }
  return result;
}

static_assert(Factorial(5) == 120);

// 아래 function은 고치지 않는다. test는 이것을 부른다.
long long FactorialForTest(int n) { return Factorial(n); }
