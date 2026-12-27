#include "even_numbers.h"

#include <climits>
#include <format>
#include <iostream>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> numbers;
  std::vector<int> expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, {}},
                                {{1}, {}},
                                {{2}, {2}},
                                {{0}, {0}},
                                {{1, 3, 5}, {}},
                                {{2, 4, 6}, {2, 4, 6}},
                                {{1, 2, 3, 4}, {2, 4}},
                                {{4, 3, 2, 1}, {4, 2}},
                                {{2, 2, 2}, {2, 2, 2}},
                                {{-1}, {}},
                                {{-2}, {-2}},
                                {{-4, -3, -2}, {-4, -2}},
                                {{5, 0, 5}, {0}},
                                {{10, 11, 12, 13}, {10, 12}},
                                {{INT_MAX}, {}},
                                {{INT_MIN}, {INT_MIN}},
                                {{7, 8}, {8}},
                                {{8, 7}, {8}},
                                {{6, 1, 6}, {6, 6}},
                                {{100, 101, 102}, {100, 102}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> actual{EvenNumbers(test.numbers)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: 기대한 값", number);
      for (const int value : test.expected) {
        std::cout << ' ' << value;
      }
      std::cout << ", 실제 값";
      for (const int value : actual) {
        std::cout << ' ' << value;
      }
      std::cout << '\n';
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
