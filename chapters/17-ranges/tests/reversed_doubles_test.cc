#include "reversed_doubles.h"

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
                                {{1}, {2}},
                                {{2}, {4}},
                                {{-1}, {-2}},
                                {{-2}, {-4}},
                                {{0}, {0}},
                                {{1, 2}, {4, 2}},
                                {{2, 1}, {2, 4}},
                                {{1, 2, 3, 4}, {8, 6, 4, 2}},
                                {{4, 3, 2, 1}, {2, 4, 6, 8}},
                                {{1, 3, 5}, {10, 6, 2}},
                                {{2, 4, 6}, {12, 8, 4}},
                                {{-3, -2, -1, 0}, {0, -2, -4, -6}},
                                {{5, 0, -5, 10}, {20, -10, 0, 10}},
                                {{7, 8, 9, 10, 11}, {22, 20, 18, 16, 14}},
                                {{10, 10}, {20, 20}},
                                {{3, 3, 4, 4}, {8, 8, 6, 6}},
                                {{100, -101}, {-202, 200}},
                                {{6, 5, 4, 3, 2, 1}, {2, 4, 6, 8, 10, 12}},
                                {{12, 15, 18, 21}, {42, 36, 30, 24}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> actual{ReversedDoubles(test.values)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {}: ReversedDoubles({}): 기대 {}, 실제 {}\n", number,
          ToString(test.values), ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
