#include "swap.h"

void Swap(int& a, int& b) {
  const int saved{a};
  a = b;
  b = saved;
}
