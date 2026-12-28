#include "reversed.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  std::vector<int> expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, {}},
      {{1}, {1}},
      {{1, 2}, {2, 1}},
      {{2, 1}, {1, 2}},
      {{1, 2, 3}, {3, 2, 1}},
      {{3, 3, 3}, {3, 3, 3}},
      {{-1, 0, 1}, {1, 0, -1}},
      {{5, 4, 3, 2, 1}, {1, 2, 3, 4, 5}},
      {{10, 20}, {20, 10}},
      {{0}, {0}},
      {{0, 0}, {0, 0}},
      {{7, 8, 9}, {9, 8, 7}},
      {{1, 1, 2}, {2, 1, 1}},
      {{2, 1, 1}, {1, 1, 2}},
      {{100, -100}, {-100, 100}},
      {{4, 5, 6, 7}, {7, 6, 5, 4}},
      {{9}, {9}},
      {{-5, -6}, {-6, -5}},
      {{1, 2, 3, 4, 5, 6, 7, 8}, {8, 7, 6, 5, 4, 3, 2, 1}},
      {{42, 0, 42}, {42, 0, 42}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> actual{Reversed(test.values)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: Reversed({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values),
                               ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
