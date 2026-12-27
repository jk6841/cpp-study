#include "make_sum.h"

#include <format>
#include <memory>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> numbers;
  bool has_value;
  int sum;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, false, 0},
                                {{0}, true, 0},
                                {{1}, true, 1},
                                {{-1}, true, -1},
                                {{5}, true, 5},
                                {{1, 2}, true, 3},
                                {{2, 1}, true, 3},
                                {{1, -1}, true, 0},
                                {{0, 0, 0}, true, 0},
                                {{1, 2, 3}, true, 6},
                                {{-1, -2, -3}, true, -6},
                                {{10, 20, 30, 40}, true, 100},
                                {{100, -50}, true, 50},
                                {{7, 7, 7, 7, 7}, true, 35},
                                {{1000000, 2000000}, true, 3000000},
                                {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, true, 55},
                                {{-100, 100, -100, 100}, true, 0},
                                {{42, 0}, true, 42},
                                {{3, 1, 4, 1, 5, 9}, true, 23},
                                {{2147483646, 1}, true, 2147483647}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::unique_ptr<int> actual{MakeSum(test.numbers)};
    const bool has_value{actual != nullptr};
    const int sum{has_value ? *actual : 0};
    if (has_value != test.has_value || sum != test.sum) {
      std::cout << std::format(
          "case {}: MakeSum({}): 기대 값 {} {}, 실제 값 {} {}\n", number,
          ToString(test.numbers), test.has_value, test.sum, has_value, sum);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
