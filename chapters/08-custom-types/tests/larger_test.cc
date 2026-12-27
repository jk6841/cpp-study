#include "larger.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  Rectangle a;
  Rectangle b;
  Rectangle expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{1, 1}, {2, 2}, {2, 2}},
                                {{2, 2}, {1, 1}, {2, 2}},
                                {{1, 1}, {1, 1}, {1, 1}},
                                {{3, 4}, {2, 6}, {3, 4}},
                                {{2, 6}, {3, 4}, {2, 6}},
                                {{0, 0}, {1, 1}, {1, 1}},
                                {{1, 1}, {0, 0}, {1, 1}},
                                {{0, 5}, {5, 0}, {0, 5}},
                                {{10, 1}, {3, 3}, {10, 1}},
                                {{3, 3}, {10, 1}, {10, 1}},
                                {{5, 5}, {4, 6}, {5, 5}},
                                {{4, 6}, {5, 5}, {5, 5}},
                                {{100, 100}, {99, 101}, {100, 100}},
                                {{1, 100}, {100, 1}, {1, 100}},
                                {{7, 8}, {9, 6}, {7, 8}},
                                {{9, 6}, {7, 8}, {7, 8}},
                                {{2, 3}, {2, 4}, {2, 4}},
                                {{2, 4}, {2, 3}, {2, 4}},
                                {{1000, 1000}, {999, 999}, {1000, 1000}},
                                {{12, 0}, {1, 1}, {1, 1}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const Rectangle actual{Larger(test.a, test.b)};
    if (actual.width != test.expected.width ||
        actual.height != test.expected.height) {
      std::cout << std::format(
          "case {}: Larger({}x{}, {}x{}): 기대 {}x{}, 실제 {}x{}\n", number,
          test.a.width, test.a.height, test.b.width, test.b.height,
          test.expected.width, test.expected.height, actual.width,
          actual.height);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
