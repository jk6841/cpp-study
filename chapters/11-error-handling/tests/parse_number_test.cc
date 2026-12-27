#include "parse_number.h"

#include <format>
#include <optional>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string text;
  std::optional<int> expected;
};

std::string ToText(const std::optional<int>& value) {
  return value.has_value() ? std::to_string(*value) : "nullopt";
}

}  // namespace

int main() {
  const std::vector<Args> cases{{"0", 0},
                                {"1", 1},
                                {"7", 7},
                                {"42", 42},
                                {"007", 7},
                                {"100", 100},
                                {"123456789", 123456789},
                                {"999999999", 999999999},
                                {"000", 0},
                                {"90210", 90210},
                                {"", std::nullopt},
                                {" ", std::nullopt},
                                {"a", std::nullopt},
                                {"12a", std::nullopt},
                                {"a12", std::nullopt},
                                {"-1", std::nullopt},
                                {"+5", std::nullopt},
                                {"1.5", std::nullopt},
                                {" 3", std::nullopt},
                                {"1234567890", std::nullopt}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::optional<int> actual{ParseNumber(test.text)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {}: ParseNumber(\"{}\"): 기대 {}, 실제 {}\n", number, test.text,
          ToText(test.expected), ToText(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
