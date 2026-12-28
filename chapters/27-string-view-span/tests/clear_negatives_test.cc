#include "clear_negatives.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  std::vector<int> expected;
};

std::vector<int> Cleared(std::vector<int> values) {
  ClearNegatives(values);
  return values;
}

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, {}},
      {{1}, {1}},
      {{0}, {0}},
      {{-1}, {0}},
      {{-1, -2}, {0, 0}},
      {{1, 2}, {1, 2}},
      {{-1, 2}, {0, 2}},
      {{1, -2}, {1, 0}},
      {{0, -1, 0}, {0, 0, 0}},
      {{5, -5, 5, -5}, {5, 0, 5, 0}},
      {{-10, -10, -10, -10, -10, -10}, {0, 0, 0, 0, 0, 0}},
      {{3, 2, 1}, {3, 2, 1}},
      {{-3, -2, -1, 0, 1, 2, 3}, {0, 0, 0, 0, 1, 2, 3}},
      {{100, -100}, {100, 0}},
      {{-2147483647 - 1}, {0}},
      {{2147483647, -1}, {2147483647, 0}},
      {{7, -7, 7}, {7, 0, 7}},
      {{-1, 0, 1}, {0, 0, 1}},
      {{4, 4, -4}, {4, 4, 0}},
      {{-9, 8, -7, 6}, {0, 8, 0, 6}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> actual{Cleared(test.values)};
    if (actual != test.expected) {
      std::cout << std::format("case {} ClearNegatives({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values),
                               ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
