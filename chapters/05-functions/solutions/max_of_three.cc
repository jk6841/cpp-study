#include "max_of_three.h"

namespace {

int Max(int a, int b) {
  if (a > b) {
    return a;
  }
  return b;
}

}  // namespace

int MaxOfThree(int a, int b, int c) { return Max(Max(a, b), c); }
