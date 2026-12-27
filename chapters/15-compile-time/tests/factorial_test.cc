#include "factorial.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int n;
  long long expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{0, 1LL},
                                {1, 1LL},
                                {2, 2LL},
                                {3, 6LL},
                                {4, 24LL},
                                {5, 120LL},
                                {6, 720LL},
                                {7, 5040LL},
                                {8, 40320LL},
                                {9, 362880LL},
                                {10, 3628800LL},
                                {11, 39916800LL},
                                {12, 479001600LL},
                                {13, 6227020800LL},
                                {14, 87178291200LL},
                                {15, 1307674368000LL},
                                {16, 20922789888000LL},
                                {17, 355687428096000LL},
                                {18, 6402373705728000LL},
                                {19, 121645100408832000LL}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const long long actual{FactorialForTest(test.n)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: Factorial({}): 기대 {}, 실제 {}\n",
                               number, test.n, test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
