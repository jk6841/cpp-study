#include "largest.h"

#include <climits>
#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> numbers;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, 0},
                                {{5}, 5},
                                {{-5}, -5},
                                {{1, 2, 3}, 3},
                                {{3, 2, 1}, 3},
                                {{2, 3, 1}, 3},
                                {{7, 7, 7}, 7},
                                {{-3, -1, -2}, -1},
                                {{-10, -20}, -10},
                                {{0, -1}, 0},
                                {{-1, 0}, 0},
                                {{1, 100, 1}, 100},
                                {{100, 1, 1}, 100},
                                {{1, 1, 100}, 100},
                                {{INT_MIN}, INT_MIN},
                                {{INT_MIN, INT_MIN}, INT_MIN},
                                {{INT_MAX, 0}, INT_MAX},
                                {{INT_MIN, INT_MAX}, INT_MAX},
                                {{4, 9, 2, 9, 4}, 9},
                                {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 10}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    if (!ExpectEqual(std::format("case {}: Largest", number),
                     Largest(test.numbers), test.expected)) {
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
