#include "max_of_three.h"

#include <climits>
#include <format>
#include <iterator>

#include "run_cases.h"

namespace {

struct Args {
  int a;
  int b;
  int c;
  int expected;
};

constexpr Args kCases[] = {{1, 2, 3, 3},
                           {1, 3, 2, 3},
                           {2, 1, 3, 3},
                           {2, 3, 1, 3},
                           {3, 1, 2, 3},
                           {3, 2, 1, 3},
                           {5, 5, 1, 5},
                           {5, 1, 5, 5},
                           {1, 5, 5, 5},
                           {7, 7, 7, 7},
                           {0, 0, 0, 0},
                           {-1, -2, -3, -1},
                           {-3, -2, -1, -1},
                           {-2, -1, -3, -1},
                           {-5, 0, 5, 5},
                           {100, -100, 0, 100},
                           {INT_MIN, INT_MAX, 0, INT_MAX},
                           {INT_MIN, INT_MIN, INT_MIN, INT_MIN},
                           {INT_MAX, INT_MIN, INT_MIN, INT_MAX},
                           {INT_MIN, INT_MIN, -1, -1}};

}  // namespace

int main() {
  int failures{};
  for (const Args& test : kCases) {
    const auto call =
        std::format("MaxOfThree({}, {}, {})", test.a, test.b, test.c);
    if (!ExpectEqual(call, MaxOfThree(test.a, test.b, test.c), test.expected)) {
      ++failures;
    }
  }
  return Report(std::size(kCases), failures);
}
