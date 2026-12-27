#include "count_primes.h"

namespace {

bool IsPrime(int n) {
  if (n < 2) {
    return false;
  }
  for (int i{2}; i <= n / i; ++i) {
    if (n % i == 0) {
      return false;
    }
  }
  return true;
}

}  // namespace

int CountPrimes(int n) {
  int count{};
  for (int i{2}; i <= n; ++i) {
    if (IsPrime(i)) {
      ++count;
    }
  }
  return count;
}
