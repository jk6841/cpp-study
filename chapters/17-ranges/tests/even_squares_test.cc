#include "even_squares.h"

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
                                {{1}, {}},
                                {{2}, {4}},
                                {{-1}, {}},
                                {{-2}, {4}},
                                {{0}, {0}},
                                {{1, 2}, {4}},
                                {{2, 1}, {4}},
                                {{1, 2, 3, 4}, {4, 16}},
                                {{4, 3, 2, 1}, {16, 4}},
                                {{1, 3, 5}, {}},
                                {{2, 4, 6}, {4, 16, 36}},
                                {{-3, -2, -1, 0}, {4, 0}},
                                {{5, 0, -5, 10}, {0, 100}},
                                {{7, 8, 9, 10, 11}, {64, 100}},
                                {{10, 10}, {100, 100}},
                                {{3, 3, 4, 4}, {16, 16}},
                                {{100, -101}, {10000}},
                                {{6, 5, 4, 3, 2, 1}, {36, 16, 4}},
                                {{12, 15, 18, 21}, {144, 324}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> actual{EvenSquares(test.values)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: EvenSquares({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values),
                               ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
