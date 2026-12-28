#include "row_sums.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> grid;
  int cols;
  std::vector<int> expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{1}, 1, {1}},
                                {{1, 2}, 1, {1, 2}},
                                {{1, 2}, 2, {3}},
                                {{1, 2, 3, 4}, 2, {3, 7}},
                                {{1, 2, 3, 4}, 1, {1, 2, 3, 4}},
                                {{1, 2, 3, 4}, 4, {10}},
                                {{1, 2, 3, 4, 5, 6}, 3, {6, 15}},
                                {{1, 2, 3, 4, 5, 6}, 2, {3, 7, 11}},
                                {{}, 3, {}},
                                {{0, 0, 0}, 3, {0}},
                                {{-1, 1}, 2, {0}},
                                {{-5, -5, 5, 5}, 2, {-10, 10}},
                                {{10, 20, 30}, 1, {10, 20, 30}},
                                {{7, 7, 7, 7, 7, 7, 7, 7, 7}, 3, {21, 21, 21}},
                                {{100, -100, 50, -50}, 2, {0, 0}},
                                {{9, 8, 7, 6, 5, 4, 3, 2}, 4, {30, 14}},
                                {{1, 1, 1, 1, 1}, 5, {5}},
                                {{2, 4, 6, 8, 10, 12}, 6, {42}},
                                {{3, 1, 4, 1, 5, 9, 2, 6}, 2, {4, 5, 14, 8}},
                                {{5, 0, 0, 0, 5, 0, 0, 0, 5}, 3, {5, 5, 5}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> actual{RowSums(test.grid, test.cols)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: {}, cols {}: 기대 {}, 실제 {}\n",
                               number, ToString(test.grid), test.cols,
                               ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
