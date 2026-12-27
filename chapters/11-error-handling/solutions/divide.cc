#include "divide.h"

#include <climits>
#include <stdexcept>

int Divide(int a, int b) {
  if (b == 0) {
    throw std::invalid_argument{"0으로 나눌 수 없습니다."};
  }
  if (a == INT_MIN && b == -1) {
    throw std::overflow_error{"결과가 int를 벗어납니다."};
  }
  return a / b;
}
