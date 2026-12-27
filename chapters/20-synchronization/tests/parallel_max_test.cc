#include "parallel_max.h"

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
                                {{-1}, -1},
                                {{0}, 0},
                                {{1, 2}, 2},
                                {{2, 1}, 2},
                                {{-5, -3}, -3},
                                {{-3, -5}, -3},
                                {{1, 2, 3}, 3},
                                {{3, 2, 1}, 3},
                                {{2, 3, 1}, 3},
                                {{7, 7, 7}, 7},
                                {{0, -1, -2}, 0},
                                {{10, 20, 30, 40, 50}, 50},
                                {{50, 40, 30, 20, 10}, 50},
                                {{1, 100, 1}, 100},
                                {{-100, -50, -75}, -50},
                                {{5, 9, 2, 8, 6, 1}, 9},
                                {{1000, 999}, 1000},
                                {{4, 4, 4, 8}, 8}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{ParallelMax(test.values)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: ParallelMax({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values), test.expected,
                               actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
