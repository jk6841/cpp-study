#include "find_index.h"

#include <format>
#include <optional>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> numbers;
  int target;
  std::optional<int> expected;
};

std::string ToText(const std::optional<int>& value) {
  return value.has_value() ? std::to_string(*value) : "nullopt";
}

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, 1, std::nullopt},
                                {{1}, 1, 0},
                                {{1}, 2, std::nullopt},
                                {{1, 2, 3}, 1, 0},
                                {{1, 2, 3}, 2, 1},
                                {{1, 2, 3}, 3, 2},
                                {{1, 2, 3}, 0, std::nullopt},
                                {{5, 5, 5}, 5, 0},
                                {{1, 5, 5}, 5, 1},
                                {{3, 1, 3}, 3, 0},
                                {{-1, -2}, -2, 1},
                                {{-1, -2}, 2, std::nullopt},
                                {{0, 0}, 0, 0},
                                {{9, 8, 7, 6, 5}, 5, 4},
                                {{9, 8, 7, 6, 5}, 4, std::nullopt},
                                {{0}, 0, 0},
                                {{2, 4, 6, 4}, 4, 1},
                                {{10}, -10, std::nullopt},
                                {{1, 1, 2}, 2, 2},
                                {{7, 0, 7, 0}, 0, 1}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::optional<int> actual{FindIndex(test.numbers, test.target)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: FindIndex({}, {}): 기대 {}, 실제 {}\n",
                               number, ToString(test.numbers), test.target,
                               ToText(test.expected), ToText(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
