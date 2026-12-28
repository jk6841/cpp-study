#include "first_repeated.h"

#include <format>
#include <optional>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  std::optional<int> expected;
};

std::string Show(std::optional<int> value) {
  return value.has_value() ? std::to_string(*value) : "nullopt";
}

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, std::nullopt},
      {{1}, std::nullopt},
      {{1, 1}, 1},
      {{1, 2}, std::nullopt},
      {{1, 2, 1}, 1},
      {{1, 2, 2, 1}, 2},
      {{2, 1, 1, 2}, 1},
      {{3, 4, 5}, std::nullopt},
      {{0, 0}, 0},
      {{-1, 2, -1}, -1},
      {{5, 6, 7, 6, 5}, 6},
      {{9, 9, 8, 8}, 9},
      {{1, 2, 3, 4, 1}, 1},
      {{4, 3, 2, 3, 4}, 3},
      {{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19},
       std::nullopt},
      {{0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10,
        11, 12, 13, 14, 15, 16, 17, 18, 19, 0},
       0},
      {{7, 1, 2, 3, 7, 1}, 7},
      {{10, 20, 20, 10}, 20},
      {{-5, -4, -3, -2}, std::nullopt},
      {{100, 200, 100, 200}, 100}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::optional<int> actual{FirstRepeated(test.values)};
    if (actual != test.expected) {
      std::cout << std::format("case {} FirstRepeated({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values),
                               Show(test.expected), Show(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
