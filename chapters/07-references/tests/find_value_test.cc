#include "find_value.h"

#include <climits>
#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> numbers;
  int target;
  int index;  // -1이면 nullptr를 기대한다.
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, 1, -1},
                                {{1}, 1, 0},
                                {{1}, 2, -1},
                                {{1, 2, 3}, 1, 0},
                                {{1, 2, 3}, 2, 1},
                                {{1, 2, 3}, 3, 2},
                                {{1, 2, 3}, 4, -1},
                                {{5, 5, 5}, 5, 0},
                                {{1, 5, 5}, 5, 1},
                                {{3, 1, 3}, 3, 0},
                                {{-1, -2, -3}, -3, 2},
                                {{-1, -2, -3}, 3, -1},
                                {{0, 0}, 0, 0},
                                {{9, 8, 7, 6, 5}, 5, 4},
                                {{9, 8, 7, 6, 5}, 0, -1},
                                {{INT_MIN, 0}, INT_MIN, 0},
                                {{0, INT_MAX}, INT_MAX, 1},
                                {{2, 4, 6, 4}, 4, 1},
                                {{10}, -10, -1},
                                {{1, 1, 2}, 2, 2}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int* actual{FindValue(test.numbers, test.target)};
    const int* expected{nullptr};
    if (test.index >= 0) {
      expected = &test.numbers[static_cast<std::size_t>(test.index)];
    }
    if (actual != expected) {
      std::cout << std::format(
          "case {}: FindValue({}, {}): index {}의 pointer를 기대 (-1은 "
          "nullptr)\n",
          number, ToString(test.numbers), test.target, test.index);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
