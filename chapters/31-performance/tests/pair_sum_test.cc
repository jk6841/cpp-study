#include "pair_sum.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  int target;
  bool expected;
};

std::vector<int> Evens(int n) {
  std::vector<int> values;
  for (int i{}; i < n; ++i) {
    values.push_back(i * 2);
  }
  return values;
}

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, 0, false},
                                {{1}, 2, false},
                                {{1}, 1, false},
                                {{1, 2}, 3, true},
                                {{1, 2}, 4, false},
                                {{2, 2}, 4, true},
                                {{1, 2, 3, 4}, 7, true},
                                {{1, 2, 3, 4}, 8, false},
                                {{5, -5}, 0, true},
                                {{-3, -4}, -7, true},
                                {{0, 0}, 0, true},
                                {{0}, 0, false},
                                {{10, 20, 30}, 40, true},
                                {{10, 20, 30}, 60, false},
                                {{3, 1, 4, 1, 5}, 2, true},
                                {{3, 1, 4, 1, 5}, 10, false},
                                {{9, 8, 7, 6}, 15, true},
                                {{100, 200, 300}, 250, false},
                                {{4, 4, 4}, 8, true},
                                {{1, 3, 5, 7, 9}, 16, true},
                                {Evens(200000), 1, false},
                                {Evens(200000), 799994, true}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const bool actual{HasPairWithSum(test.values, test.target)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {}: target {}, 값 {}개: 기대 {}, 실제 {}\n", number,
          test.target, test.values.size(), test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
