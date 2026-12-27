#include "first_positives.h"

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
                                {{-1}, {}},
                                {{-2}, {}},
                                {{0}, {}},
                                {{1, 2}, {1, 2}},
                                {{2, 1}, {2, 1}},
                                {{1, 2, 3, 4}, {1, 2, 3}},
                                {{4, 3, 2, 1}, {4, 3, 2}},
                                {{1, 3, 5}, {1, 3, 5}},
                                {{2, 4, 6}, {2, 4, 6}},
                                {{-3, -2, -1, 0}, {}},
                                {{5, 0, -5, 10}, {5, 10}},
                                {{7, 8, 9, 10, 11}, {7, 8, 9}},
                                {{10, 10}, {10, 10}},
                                {{3, 3, 4, 4}, {3, 3, 4}},
                                {{100, -101}, {100}},
                                {{6, 5, 4, 3, 2, 1}, {6, 5, 4}},
                                {{12, 15, 18, 21}, {12, 15, 18}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> actual{FirstPositives(test.values)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {}: FirstPositives({}): 기대 {}, 실제 {}\n", number,
          ToString(test.values), ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
