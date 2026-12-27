#include "first_negative.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, -1},
                                {{1}, -1},
                                {{2}, -1},
                                {{-1}, 0},
                                {{1, 2}, -1},
                                {{2, 1}, -1},
                                {{3, 1, 2}, -1},
                                {{1, 2, 3}, -1},
                                {{3, 2, 1}, -1},
                                {{5, 5, 5}, -1},
                                {{0, -1, 1}, 1},
                                {{-3, -2, -1}, 0},
                                {{10, 7, 8, 9}, -1},
                                {{4, 0, 4, 0}, -1},
                                {{1, 3, 5, 7}, -1},
                                {{2, 4, 6, 8}, -1},
                                {{100, -100, 50}, 1},
                                {{1, 2, 3, 4, 5, 6}, -1},
                                {{7, 7, -7, -7}, 2},
                                {{9, 8, 7, 6, 5, 4}, -1}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{FirstNegative(test.values)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: FirstNegative({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values), test.expected,
                               actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
