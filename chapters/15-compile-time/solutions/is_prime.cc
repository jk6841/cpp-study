#include "is_prime.h"

constexpr bool IsPrime(int n) {
  if (n < 2) {
    return false;
  }
  for (int d{2}; d <= n / d; ++d) {
    if (n % d == 0) {
      return false;
    }
  }
  return true;
}

static_assert(IsPrime(7));
static_assert(!IsPrime(9));

// 아래 function은 고치지 않는다. test는 이것을 부른다.
bool IsPrimeForTest(int n) { return IsPrime(n); }
