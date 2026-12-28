#include "average.h"

#include <vector>

// TODO: test가 실패하는 이유를 찾아 고친다.
double Average(const std::vector<int>& values) {
  if (values.empty()) {
    return 0.0;
  }
  int sum{};
  for (const int value : values) {
    sum += value;
  }
  return sum / static_cast<int>(values.size());
}
