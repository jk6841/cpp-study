#include "replace_char.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string text;
  char from;
  char to;
  std::string expected;
  int count;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{"", 'a', 'b', "", 0},
                                {"a", 'a', 'b', "b", 1},
                                {"b", 'a', 'c', "b", 0},
                                {"aaa", 'a', 'b', "bbb", 3},
                                {"banana", 'a', 'o', "bonono", 3},
                                {"banana", 'b', 'B', "Banana", 1},
                                {"banana", 'z', 'a', "banana", 0},
                                {"a b c", ' ', '_', "a_b_c", 2},
                                {"   ", ' ', '-', "---", 3},
                                {"abc", 'c', 'a', "aba", 1},
                                {"Aa", 'a', 'x', "Ax", 1},
                                {"Aa", 'A', 'x', "xa", 1},
                                {"1010", '0', '1', "1111", 2},
                                {"1010", '1', '0', "0000", 2},
                                {"aaaa", 'a', 'a', "aaaa", 4},
                                {"hello", 'l', 'L', "heLLo", 2},
                                {"a,b,c", ',', ';', "a;b;c", 2},
                                {"xyz", 'x', 'z', "zyz", 1},
                                {"end.", '.', '!', "end!", 1},
                                {"mississippi", 's', 'S', "miSSiSSippi", 4}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::string text{test.text};
    const int count{ReplaceChar(text, test.from, test.to)};
    if (text != test.expected || count != test.count) {
      std::cout << std::format(
          "case {}: ReplaceChar(\"{}\", '{}', '{}'): 기대 \"{}\" {}개, 실제 "
          "\"{}\" {}개\n",
          number, test.text, test.from, test.to, test.expected, test.count,
          text, count);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
