#include "sum_span.h"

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
      {{0}, 0},
      {{-1}, -1},
      {{1, 2}, 3},
      {{1, 2, 3}, 6},
      {{-1, 1}, 0},
      {{10, 20, 30}, 60},
      {{-5, -5}, -10},
      {{100, 100, 100, 100, 100, 100, 100, 100, 100, 100}, 1000},
      {{1, -2, 3, -4}, -2},
      {{7, 7, 7}, 21},
      {{1000000, 2000000}, 3000000},
      {{0, 0, 0}, 0},
      {{5}, 5},
      {{2, 4, 6, 8}, 20},
      {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 55},
      {{-100, 50}, -50},
      {{9, 8, 7}, 24},
      {{2147483646, 1}, 2147483647}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{Sum(test.values)};
    if (actual != test.expected) {
      std::cout << std::format("case {} Sum({}): 기대 {}, 실제 {}\n", number,
                               ToString(test.values), test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
