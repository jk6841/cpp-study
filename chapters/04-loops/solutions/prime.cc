#include "prime.h"

bool IsPrime(int n) {
  if (n < 2) {
    return false;
  }
  // 약수가 있으면 그중 하나는 n의 제곱근 이하이다.
  for (int i{2}; i <= n / i; ++i) {
    if (n % i == 0) {
      return false;
    }
  }
  return true;
}
