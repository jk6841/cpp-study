#include "kind.h"

#include <format>
#include <iostream>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string input;
  std::string actual;
  std::string expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {"0", Kind(0), "integer"},
      {"7", Kind(7), "integer"},
      {"-3", Kind(-3), "integer"},
      {"100L", Kind(100L), "integer"},
      {"'a'", Kind('a'), "integer"},
      {"true", Kind(true), "integer"},
      {"5U", Kind(5U), "integer"},
      {"1LL", Kind(1LL), "integer"},
      {"0.0", Kind(0.0), "floating"},
      {"2.5", Kind(2.5), "floating"},
      {"-1.5", Kind(-1.5), "floating"},
      {"3.0F", Kind(3.0F), "floating"},
      {"1e9", Kind(1e9), "floating"},
      {"2.0L", Kind(2.0L), "floating"},
      {"std::string{\"a\"}", Kind(std::string{"a"}), "other"},
      {"std::string{}", Kind(std::string{}), "other"},
      {"std::string{\"42\"}", Kind(std::string{"42"}), "other"},
      {"std::vector<int>{}", Kind(std::vector<int>{}), "other"},
      {"std::vector<int>{1}", Kind(std::vector<int>{1}), "other"},
      {"std::vector<int>{2, 3}", Kind(std::vector<int>{2, 3}), "other"},
  };
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    if (test.actual != test.expected) {
      std::cout << std::format("case {}: Kind({}): 기대 \"{}\", 실제 \"{}\"\n",
                               number, test.input, test.expected, test.actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
