#include "is_palindrome.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string text;
  bool expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {"", true},       {"a", true},      {"aa", true},      {"ab", false},
      {"aba", true},    {"abc", false},   {"abba", true},    {"abab", false},
      {"level", true},  {"radar", true},  {"hello", false},  {"abcba", true},
      {"abcda", false}, {"abccba", true}, {"abcdba", false}, {"Aa", false},
      {"12321", true},  {"12331", false}, {"a a", true},     {"ab ", false},
      {"xyzzyx", true}, {"aaaaab", false}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    if (!ExpectEqual(
            std::format("case {}: IsPalindrome(\"{}\")", number, test.text),
            IsPalindrome(test.text), test.expected)) {
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
