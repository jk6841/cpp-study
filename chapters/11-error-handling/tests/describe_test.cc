#include "describe.h"

#include <format>
#include <string>
#include <variant>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::variant<int, std::string> value;
  std::string expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{0, "integer: 0"},
                                {1, "integer: 1"},
                                {-1, "integer: -1"},
                                {5, "integer: 5"},
                                {42, "integer: 42"},
                                {100, "integer: 100"},
                                {-100, "integer: -100"},
                                {2147483647, "integer: 2147483647"},
                                {7, "integer: 7"},
                                {1000, "integer: 1000"},
                                {std::string{""}, "string: "},
                                {std::string{"a"}, "string: a"},
                                {std::string{"abc"}, "string: abc"},
                                {std::string{"hello"}, "string: hello"},
                                {std::string{"5"}, "string: 5"},
                                {std::string{"-1"}, "string: -1"},
                                {std::string{" "}, "string:  "},
                                {std::string{"a b"}, "string: a b"},
                                {std::string{"integer"}, "string: integer"},
                                {std::string{"C++20"}, "string: C++20"}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::string actual{Describe(test.value)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: 기대 \"{}\", 실제 \"{}\"\n", number,
                               test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
