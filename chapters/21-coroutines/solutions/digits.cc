#include "digits.h"

Generator<int> Digits(int number) {
  do {
    co_yield number % 10;
    number /= 10;
  } while (number > 0);
}
