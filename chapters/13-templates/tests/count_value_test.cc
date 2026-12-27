#include "count_value.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  int target;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, 1, 0},
                                {{1}, 1, 1},
                                {{1}, 2, 0},
                                {{1, 1}, 1, 2},
                                {{1, 2, 1}, 1, 2},
                                {{1, 2, 3}, 3, 1},
                                {{3, 3, 3}, 3, 3},
                                {{3, 3, 3}, 4, 0},
                                {{0, 0, 1}, 0, 2},
                                {{-1, 1, -1}, -1, 2},
                                {{5, 4, 3, 2, 1}, 1, 1},
                                {{5, 4, 3, 2, 1}, 5, 1},
                                {{2, 2, 3, 2}, 2, 3},
                                {{10, 100, 1000}, 100, 1},
                                {{7}, 0, 0},
                                {{0}, 0, 1},
                                {{9, 8, 9, 8, 9}, 9, 3},
                                {{9, 8, 9, 8, 9}, 8, 2},
                                {{1, 2, 3, 4, 5, 6, 7}, 8, 0},
                                {{-5, -5, -5, -5}, -5, 4}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::vector<std::string> words;
    for (const int value : test.values) {
      words.push_back(std::to_string(value));
    }
    const int numbers{CountValue(test.values, test.target)};
    const int strings{CountValue(words, std::to_string(test.target))};
    if (numbers != test.expected || strings != test.expected) {
      std::cout << std::format(
          "case {}: CountValue({}, {}): 기대 {}, 실제 {} {}\n", number,
          ToString(test.values), test.target, test.expected, numbers, strings);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
