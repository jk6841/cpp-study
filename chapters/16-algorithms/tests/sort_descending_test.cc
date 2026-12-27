#include "sort_descending.h"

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
                                {{2}, {2}},
                                {{-1}, {-1}},
                                {{1, 2}, {2, 1}},
                                {{2, 1}, {2, 1}},
                                {{3, 1, 2}, {3, 2, 1}},
                                {{1, 2, 3}, {3, 2, 1}},
                                {{3, 2, 1}, {3, 2, 1}},
                                {{5, 5, 5}, {5, 5, 5}},
                                {{0, -1, 1}, {1, 0, -1}},
                                {{-3, -2, -1}, {-1, -2, -3}},
                                {{10, 7, 8, 9}, {10, 9, 8, 7}},
                                {{4, 0, 4, 0}, {4, 4, 0, 0}},
                                {{1, 3, 5, 7}, {7, 5, 3, 1}},
                                {{2, 4, 6, 8}, {8, 6, 4, 2}},
                                {{100, -100, 50}, {100, 50, -100}},
                                {{1, 2, 3, 4, 5, 6}, {6, 5, 4, 3, 2, 1}},
                                {{7, 7, -7, -7}, {7, 7, -7, -7}},
                                {{9, 8, 7, 6, 5, 4}, {9, 8, 7, 6, 5, 4}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> actual{SortDescending(test.values)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {}: SortDescending({}): 기대 {}, 실제 {}\n", number,
          ToString(test.values), ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
