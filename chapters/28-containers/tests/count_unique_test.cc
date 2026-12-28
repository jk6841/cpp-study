#include "count_unique.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, 0},
      {{1}, 1},
      {{0}, 1},
      {{1, 1}, 1},
      {{1, 2}, 2},
      {{1, 2, 3}, 3},
      {{3, 2, 1}, 3},
      {{5, 5, 5, 5}, 1},
      {{1, 2, 1, 2}, 2},
      {{-1, 1}, 2},
      {{-1, -1}, 1},
      {{0, 0, 1}, 2},
      {{10, 20, 30, 10}, 3},
      {{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}, 10},
      {{7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7},
       1},
      {{1, 3, 5, 3, 1}, 3},
      {{100, -100, 100}, 2},
      {{2, 2, 3, 3, 4, 4}, 3},
      {{9, 8, 9, 7, 9}, 3},
      {{0, 1, 2, 3, 4, 0, 1, 2, 3, 4, 0, 1, 2, 3, 4}, 5}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{CountUnique(test.values)};
    if (actual != test.expected) {
      std::cout << std::format("case {} CountUnique({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values), test.expected,
                               actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
