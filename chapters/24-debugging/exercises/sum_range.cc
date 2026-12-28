#include "sum_range.h"

// TODO: test가 실패하는 이유를 찾아 고친다.
int SumRange(int first, int last) {
  int sum{};
  for (int i{first}; i < last; ++i) {
    sum += i;
  }
  return sum;
}
