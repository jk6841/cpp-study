#include "fibonacci.h"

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
  const std::vector<Args> cases{{0, 0LL},
                                {1, 1LL},
                                {2, 1LL},
                                {3, 2LL},
                                {4, 3LL},
                                {5, 5LL},
                                {6, 8LL},
                                {7, 13LL},
                                {8, 21LL},
                                {10, 55LL},
                                {12, 144LL},
                                {15, 610LL},
                                {20, 6765LL},
                                {30, 832040LL},
                                {40, 102334155LL},
                                {46, 1836311903LL},
                                {47, 2971215073LL},
                                {60, 1548008755920LL},
                                {80, 23416728348467685LL},
                                {90, 2880067194370816120LL}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const long long actual{FibonacciForTest(test.n)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: Fibonacci({}): 기대 {}, 실제 {}\n",
                               number, test.n, test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
