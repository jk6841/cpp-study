#include <format>
#include <iostream>
#include <vector>

#include "run_cases.h"

// GCC 13에서는 #include를 모두 마친 뒤에 import한다.
import rectangle;

namespace {

struct Args {
  int width;
  int height;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{0, 0, 0},
                                {0, 1, 2},
                                {1, 0, 2},
                                {1, 1, 5},
                                {1, 2, 8},
                                {2, 1, 8},
                                {2, 3, 16},
                                {3, 2, 16},
                                {4, 4, 32},
                                {5, 7, 59},
                                {7, 5, 59},
                                {10, 10, 140},
                                {10, 1, 32},
                                {1, 10, 32},
                                {100, 200, 20600},
                                {123, 4, 746},
                                {9, 9, 117},
                                {8, 0, 16},
                                {1000, 1000, 1004000},
                                {12, 34, 500}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{AreaPlusPerimeter(Rectangle{test.width, test.height})};
    if (actual != test.expected) {
      std::cout << std::format("case {}: ({}): 기대 {}, 실제 {}\n", number,
                               std::format("{}, {}", test.width, test.height),
                               test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
