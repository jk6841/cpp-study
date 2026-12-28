#include "largest.h"

#include <vector>

// TODO: test가 실패하는 이유를 찾아 고친다.
int Largest(const std::vector<int>& values) {
  int largest{};
  for (const int value : values) {
    if (value > largest) {
      largest = value;
    }
  }
  return largest;
}
