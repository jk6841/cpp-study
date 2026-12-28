#include "average.h"

#include <cmath>
#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  double expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, 0.0},
                                {{1}, 1.0},
                                {{1, 2}, 1.5},
                                {{2, 4}, 3.0},
                                {{1, 2, 2}, 1.6666666666666667},
                                {{10, 20, 30}, 20.0},
                                {{-1, -2}, -1.5},
                                {{-5, 5}, 0.0},
                                {{0, 0, 0}, 0.0},
                                {{3, 4}, 3.5},
                                {{7, 7, 7}, 7.0},
                                {{1, 1, 1, 2}, 1.25},
                                {{100, 101}, 100.5},
                                {{5}, 5.0},
                                {{-7}, -7.0},
                                {{1, 2, 3, 4}, 2.5},
                                {{9, 10, 10}, 9.666666666666666},
                                {{0, 1}, 0.5},
                                {{50, 0}, 25.0},
                                {{2, 3, 5, 7}, 4.25}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const double actual{Average(test.values)};
    if (std::abs(actual - test.expected) > 1e-9) {
      std::cout << std::format("case {}: Average({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values), test.expected,
                               actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
