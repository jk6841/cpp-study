#include "count_char.h"

#include <format>
#include <string_view>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string_view text;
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
                                {"1001", '0', 2},
                                {"1001", '1', 2},
                                {"hello world", 'o', 2},
                                {"hello world", 'l', 3},
                                {"mississippi", 's', 4},
                                {"mississippi", 'i', 4},
                                {"a,b,,c", ',', 3},
                                {"xyz", 'x', 1}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{CountChar(test.text, test.target)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {} CountChar(\"{}\", '{}'): 기대 {}, 실제 {}\n", number,
          test.text, test.target, test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
