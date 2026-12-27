#include "parallel_squares.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  std::vector<int> expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, {}},
                                {{1}, {1}},
                                {{5}, {25}},
                                {{1, 2}, {1, 4}},
                                {{2, 1}, {4, 1}},
                                {{1, 2, 3}, {1, 4, 9}},
                                {{3, 2, 1}, {9, 4, 1}},
                                {{0, 0}, {0, 0}},
                                {{-1, 1}, {1, 1}},
                                {{7, 7, 7}, {49, 49, 49}},
                                {{10, 20, 30, 40}, {100, 400, 900, 1600}},
                                {{9, 8, 7, 6, 5}, {81, 64, 49, 36, 25}},
                                {{1, 3, 5, 7, 9}, {1, 9, 25, 49, 81}},
                                {{100}, {10000}},
                                {{-5, -4, -3}, {25, 16, 9}},
                                {{4, 4, 5, 5}, {16, 16, 25, 25}},
                                {{1, 0, 1, 0, 1}, {1, 0, 1, 0, 1}},
                                {{11, 22, 33}, {121, 484, 1089}},
                                {{6, 5, 4, 3, 2, 1}, {36, 25, 16, 9, 4, 1}},
                                {{42, 43}, {1764, 1849}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> actual{ParallelSquares(test.values)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {}: ParallelSquares({}): 기대 {}, 실제 {}\n", number,
          ToString(test.values), ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
