#include "most_frequent.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<std::string> words;
  std::string expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, ""},
      {{"a"}, "a"},
      {{"a", "a"}, "a"},
      {{"a", "b"}, "a"},
      {{"b", "a"}, "a"},
      {{"a", "b", "b"}, "b"},
      {{"b", "b", "a", "a"}, "a"},
      {{"c", "b", "a"}, "a"},
      {{"x", "y", "z", "y"}, "y"},
      {{"dog", "cat", "dog"}, "dog"},
      {{"cat", "dog"}, "cat"},
      {{"the", "the", "a", "a", "a"}, "a"},
      {{"z", "z", "z", "a"}, "z"},
      {{"one", "two", "three", "two", "three"}, "three"},
      {{"aa", "a"}, "a"},
      {{"a", "aa"}, "a"},
      {{"B", "b"}, "B"},
      {{"k", "j", "i", "h", "g"}, "g"},
      {{"m", "n", "m", "n", "o", "o", "o"}, "o"},
      {{"pear", "apple", "pear", "apple", "kiwi"}, "apple"}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::string actual{MostFrequent(test.words)};
    if (actual != test.expected) {
      std::cout << std::format("case {} (단어 {}개): 기대 {}, 실제 {}\n",
                               number, test.words.size(), test.expected,
                               actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
