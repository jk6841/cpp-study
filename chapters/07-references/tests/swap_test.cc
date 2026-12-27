#include "swap.h"

#include <climits>
#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int a;
  int b;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{1, 2},
                                {2, 1},
                                {0, 0},
                                {5, 5},
                                {0, 1},
                                {1, 0},
                                {-1, 1},
                                {1, -1},
                                {-2, -3},
                                {100, 200},
                                {200, 100},
                                {7, -7},
                                {10, 0},
                                {0, 10},
                                {INT_MAX, 0},
                                {0, INT_MIN},
                                {INT_MIN, INT_MAX},
                                {INT_MAX, INT_MIN},
                                {123456, 654321},
                                {-999, -999}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    int a{test.a};
    int b{test.b};
    Swap(a, b);
    if (a != test.b || b != test.a) {
      std::cout << std::format("case {}: Swap({}, {}) 뒤의 값 {}, {}\n", number,
                               test.a, test.b, a, b);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
