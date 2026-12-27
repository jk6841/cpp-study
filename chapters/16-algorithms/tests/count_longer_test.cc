#include "count_longer.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<std::string> words;
  int length;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, 0, 0},
                                {{"a"}, 0, 1},
                                {{"a"}, 1, 0},
                                {{""}, 0, 0},
                                {{"ab", "c"}, 1, 1},
                                {{"ab", "cd"}, 1, 2},
                                {{"ab", "cd"}, 2, 0},
                                {{"a", "bb", "ccc"}, 0, 3},
                                {{"a", "bb", "ccc"}, 1, 2},
                                {{"a", "bb", "ccc"}, 2, 1},
                                {{"a", "bb", "ccc"}, 3, 0},
                                {{"hello", "hi"}, 2, 1},
                                {{"hello", "world"}, 4, 2},
                                {{"hello", "world"}, 5, 0},
                                {{"", "", ""}, 0, 0},
                                {{"x", "yy", "x", "yy"}, 1, 2},
                                {{"one", "two", "three"}, 3, 1},
                                {{"alpha", "be", "gamma"}, 4, 2},
                                {{"abc"}, -1, 1},
                                {{"", "abc"}, -1, 2}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{CountLonger(test.words, test.length)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {}: CountLonger({}): 기대 {}, 실제 {}\n", number,
          std::format("단어 {}개, {}", test.words.size(), test.length),
          test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
