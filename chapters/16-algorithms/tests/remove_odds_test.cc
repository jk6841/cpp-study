#include "remove_odds.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  std::vector<int> expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, {}},
                                {{1}, {}},
                                {{2}, {2}},
                                {{-1}, {}},
                                {{1, 2}, {2}},
                                {{2, 1}, {2}},
                                {{3, 1, 2}, {2}},
                                {{1, 2, 3}, {2}},
                                {{3, 2, 1}, {2}},
                                {{5, 5, 5}, {}},
                                {{0, -1, 1}, {0}},
                                {{-3, -2, -1}, {-2}},
                                {{10, 7, 8, 9}, {10, 8}},
                                {{4, 0, 4, 0}, {4, 0, 4, 0}},
                                {{1, 3, 5, 7}, {}},
                                {{2, 4, 6, 8}, {2, 4, 6, 8}},
                                {{100, -100, 50}, {100, -100, 50}},
                                {{1, 2, 3, 4, 5, 6}, {2, 4, 6}},
                                {{7, 7, -7, -7}, {}},
                                {{9, 8, 7, 6, 5, 4}, {8, 6, 4}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::vector<int> actual{test.values};
    RemoveOdds(actual);
    if (actual != test.expected) {
      std::cout << std::format("case {}: RemoveOdds({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values),
                               ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
