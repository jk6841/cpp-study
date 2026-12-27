#include "word_count.h"

#include <format>
#include <map>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<std::string> words;
  std::map<std::string, int> expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, {}},
      {{"a"}, {{"a", 1}}},
      {{"a", "a"}, {{"a", 2}}},
      {{"a", "b"}, {{"a", 1}, {"b", 1}}},
      {{"b", "a"}, {{"a", 1}, {"b", 1}}},
      {{"a", "b", "a"}, {{"a", 2}, {"b", 1}}},
      {{"x", "x", "x"}, {{"x", 3}}},
      {{"apple", "pear", "apple"}, {{"apple", 2}, {"pear", 1}}},
      {{"A", "a"}, {{"A", 1}, {"a", 1}}},
      {{""}, {{"", 1}}},
      {{"", ""}, {{"", 2}}},
      {{"a", " a"}, {{" a", 1}, {"a", 1}}},
      {{"one", "two", "three"}, {{"one", 1}, {"three", 1}, {"two", 1}}},
      {{"one", "two", "two", "three", "three", "three"},
       {{"one", 1}, {"three", 3}, {"two", 2}}},
      {{"z", "y", "x", "y", "z"}, {{"x", 1}, {"y", 2}, {"z", 2}}},
      {{"go", "go", "stop", "go"}, {{"go", 3}, {"stop", 1}}},
      {{"cat", "dog", "cat", "dog"}, {{"cat", 2}, {"dog", 2}}},
      {{"1", "2", "1"}, {{"1", 2}, {"2", 1}}},
      {{"hi", "Hi", "HI", "hi"}, {{"HI", 1}, {"Hi", 1}, {"hi", 2}}},
      {{"k", "k", "k", "k", "k", "k"}, {{"k", 6}}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::map<std::string, int> actual{WordCount(test.words)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {}: 단어 {}개: 기대 key {}개, 실제 key {}개\n", number,
          test.words.size(), test.expected.size(), actual.size());
      for (const auto& [word, count] : actual) {
        std::cout << std::format("  \"{}\": {}\n", word, count);
      }
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
