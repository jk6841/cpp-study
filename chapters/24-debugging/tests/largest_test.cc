#include "largest.h"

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
  const std::vector<Args> cases{{{}, 0},
                                {{1}, 1},
                                {{-1}, -1},
                                {{-5, -3}, -3},
                                {{-3, -5}, -3},
                                {{0}, 0},
                                {{0, 0}, 0},
                                {{1, 2, 3}, 3},
                                {{3, 2, 1}, 3},
                                {{-10, 0, 10}, 10},
                                {{-100}, -100},
                                {{-7, -7}, -7},
                                {{5, -5}, 5},
                                {{100, 99}, 100},
                                {{-2, -8, -1}, -1},
                                {{42}, 42},
                                {{-1, -2, -3, -4}, -1},
                                {{8, 3, 9, 1}, 9},
                                {{-50, -40, -60}, -40},
                                {{0, -1}, 0}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{Largest(test.values)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: Largest({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values), test.expected,
                               actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
