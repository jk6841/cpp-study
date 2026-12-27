#include "latch_sum.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, 0},
                                {{1}, 1},
                                {{-1}, 1},
                                {{0}, 0},
                                {{1, 2}, 5},
                                {{2, 1}, 5},
                                {{-5, -3}, 34},
                                {{-3, -5}, 34},
                                {{1, 2, 3}, 14},
                                {{3, 2, 1}, 14},
                                {{2, 3, 1}, 14},
                                {{7, 7, 7}, 147},
                                {{0, -1, -2}, 5},
                                {{10, 20, 30, 40, 50}, 5500},
                                {{50, 40, 30, 20, 10}, 5500},
                                {{1, 100, 1}, 10002},
                                {{-100, -50, -75}, 18125},
                                {{5, 9, 2, 8, 6, 1}, 211},
                                {{1000, 999}, 1998001},
                                {{4, 4, 4, 8}, 112}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{SumOfSquares(test.values)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: SumOfSquares({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values), test.expected,
                               actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
