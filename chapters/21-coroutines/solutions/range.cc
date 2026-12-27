#include "range.h"

Generator<int> Range(int first, int last) {
  for (int i{first}; i < last; ++i) {
    co_yield i;
  }
}
