#include "first_word.h"

#include <format>
#include <string_view>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string_view text;
  std::string_view expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{"", ""},
                                {"a", "a"},
                                {"hello", "hello"},
                                {"hello world", "hello"},
                                {" hello", "hello"},
                                {" hello ", "hello"},
                                {"  two words", "two"},
                                {"one two three", "one"},
                                {"   ", ""},
                                {" ", ""},
                                {"x y", "x"},
                                {"word ", "word"},
                                {"  a", "a"},
                                {"a  b", "a"},
                                {"C++ is fun", "C++"},
                                {"123 456", "123"},
                                {"안녕 세상", "안녕"},
                                {"  padded   text  ", "padded"},
                                {"no-space", "no-space"},
                                {"z    ", "z"}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::string_view actual{FirstWord(test.text)};
    if (actual != test.expected) {
      std::cout << std::format("case {} FirstWord(\"{}\"): 기대 {}, 실제 {}\n",
                               number, test.text, test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
