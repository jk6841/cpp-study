#include "reversed.h"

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
  const std::vector<Args> cases{
      {{}, {}},
      {{1}, {1}},
      {{1, 2}, {2, 1}},
      {{2, 1}, {1, 2}},
      {{1, 1}, {1, 1}},
      {{1, 2, 3}, {3, 2, 1}},
      {{3, 2, 1}, {1, 2, 3}},
      {{1, 2, 1}, {1, 2, 1}},
      {{0, 0, 0}, {0, 0, 0}},
      {{-1, 0, 1}, {1, 0, -1}},
      {{5, 4, 3, 2, 1}, {1, 2, 3, 4, 5}},
      {{10, 20, 30, 40}, {40, 30, 20, 10}},
      {{7, 7, 8}, {8, 7, 7}},
      {{8, 7, 7}, {7, 7, 8}},
      {{100}, {100}},
      {{1, 3, 5, 7, 9, 11}, {11, 9, 7, 5, 3, 1}},
      {{2, 4, 6, 8}, {8, 6, 4, 2}},
      {{-3, -2, -1}, {-1, -2, -3}},
      {{9, 0, 9, 0}, {0, 9, 0, 9}},
      {{1, 2, 3, 4, 5, 6, 7, 8}, {8, 7, 6, 5, 4, 3, 2, 1}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::vector<std::string> words;
    std::vector<std::string> expected_words;
    for (const int value : test.values) {
      words.push_back(std::to_string(value));
    }
    for (const int value : test.expected) {
      expected_words.push_back(std::to_string(value));
    }
    const std::vector<int> actual{Reversed(test.values)};
    if (actual != test.expected || Reversed(words) != expected_words) {
      std::cout << std::format("case {}: Reversed({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values),
                               ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
