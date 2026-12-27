#include "count_char.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string text;
  char target;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{"", 'a', 0},
                                {"a", 'a', 1},
                                {"b", 'a', 0},
                                {"aaa", 'a', 3},
                                {"banana", 'a', 3},
                                {"banana", 'n', 2},
                                {"banana", 'b', 1},
                                {"banana", 'z', 0},
                                {"Aa", 'a', 1},
                                {"Aa", 'A', 1},
                                {"a b c", ' ', 2},
                                {"   ", ' ', 3},
                                {"abc", 'c', 1},
                                {"abc", 'a', 1},
                                {"1010", '1', 2},
                                {"1010", '0', 2},
                                {"!!?!", '!', 3},
                                {"mississippi", 's', 4},
                                {"mississippi", 'i', 4},
                                {"line\n", '\n', 1}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    if (!ExpectEqual(std::format("case {}: CountChar(\"{}\", '{}')", number,
                                 test.text, test.target),
                     CountChar(test.text, test.target), test.expected)) {
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
