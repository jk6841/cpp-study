#include "digits.h"

int CountDigits(int n) {
  int count{};
  do {
    n /= 10;
    ++count;
  } while (n != 0);
  return count;
}
