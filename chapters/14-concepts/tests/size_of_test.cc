#include "size_of.h"

#include <format>
#include <iostream>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string input;
  int actual;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {"std::string{\"\"}", SizeOf(std::string{""}), 0},
      {"std::string{\"a\"}", SizeOf(std::string{"a"}), 1},
      {"std::string{\"ab\"}", SizeOf(std::string{"ab"}), 2},
      {"std::string{\"hello\"}", SizeOf(std::string{"hello"}), 5},
      {"std::string{\"two words\"}", SizeOf(std::string{"two words"}), 9},
      {"std::vector<int>{}", SizeOf(std::vector<int>{}), 0},
      {"std::vector<int>{1}", SizeOf(std::vector<int>{1}), 1},
      {"std::vector<int>{1, 2}", SizeOf(std::vector<int>{1, 2}), 2},
      {"std::vector<int>{1, 2, 3, 4, 5}",
       SizeOf(std::vector<int>{1, 2, 3, 4, 5}), 5},
      {"std::vector<int>{0, 0, 0}", SizeOf(std::vector<int>{0, 0, 0}), 3},
      {"0", SizeOf(0), 1},
      {"7", SizeOf(7), 1},
      {"-100", SizeOf(-100), 1},
      {"12345", SizeOf(12345), 1},
      {"2.5", SizeOf(2.5), 1},
      {"0.0", SizeOf(0.0), 1},
      {"'a'", SizeOf('a'), 1},
      {"true", SizeOf(true), 1},
      {"false", SizeOf(false), 1},
      {"100L", SizeOf(100L), 1},
  };
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    if (test.actual != test.expected) {
      std::cout << std::format("case {}: SizeOf({}): 기대 {}, 실제 {}\n",
                               number, test.input, test.expected, test.actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
