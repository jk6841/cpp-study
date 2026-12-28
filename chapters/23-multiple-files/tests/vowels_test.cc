#include "vowels.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string text;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{"", 0},
                                {"a", 1},
                                {"b", 0},
                                {"hello", 2},
                                {"HELLO", 2},
                                {"aeiou", 5},
                                {"AEIOU", 5},
                                {"xyz", 0},
                                {"Cpp Study", 1},
                                {"banana", 3},
                                {"queue", 4},
                                {"rhythm", 0},
                                {"A man a plan", 4},
                                {"12345", 0},
                                {"!?.,", 0},
                                {"education", 5},
                                {"Aa", 2},
                                {"sky blue", 2},
                                {"programming", 3},
                                {"iiiiiiii", 8}};
  int failures{};
  for (const Args& test : cases) {
    const int actual{CountVowels(test.text)};
    if (actual != test.expected) {
      std::cout << std::format("CountVowels(\"{}\"): 기대 {}, 실제 {}\n",
                               test.text, test.expected, actual);
      ++failures;
    }
  }
  return Report(cases.size(), failures);
}
