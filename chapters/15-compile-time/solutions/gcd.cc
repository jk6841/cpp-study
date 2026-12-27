#include "gcd.h"

constexpr int Gcd(int a, int b) {
  while (b != 0) {
    const int remainder{a % b};
    a = b;
    b = remainder;
  }
  return a;
}

static_assert(Gcd(12, 18) == 6);

// 아래 function은 고치지 않는다. test는 이것을 부른다.
int GcdForTest(int a, int b) { return Gcd(a, b); }
