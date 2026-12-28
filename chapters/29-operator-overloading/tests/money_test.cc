#include "money.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int left;
  int right;
  int sum;
  bool equal;
  bool less;
  bool greater;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {0, 0, 0, true, false, false},
      {1, 0, 1, false, false, true},
      {0, 1, 1, false, true, false},
      {1, 1, 2, true, false, false},
      {1, 2, 3, false, true, false},
      {2, 1, 3, false, false, true},
      {100, 100, 200, true, false, false},
      {100, 200, 300, false, true, false},
      {200, 100, 300, false, false, true},
      {-1, 1, 0, false, true, false},
      {1, -1, 0, false, false, true},
      {-5, -5, -10, true, false, false},
      {-5, -4, -9, false, true, false},
      {1000, 999, 1999, false, false, true},
      {999, 1000, 1999, false, true, false},
      {50000, 3000, 53000, false, false, true},
      {3000, 50000, 53000, false, true, false},
      {7, 8, 15, false, true, false},
      {123, 123, 246, true, false, false},
      {1000000, 2000000, 3000000, false, true, false}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const Money left{test.left};
    const Money right{test.right};
    Money total{test.left};
    const int chained{(total += right).won()};
    if ((left + right).won() != test.sum || chained != test.sum ||
        total.won() != test.sum || (left == right) != test.equal ||
        (left < right) != test.less || (left > right) != test.greater) {
      std::cout << std::format("case {}: Money{{{}}}과 Money{{{}}}\n", number,
                               test.left, test.right);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
