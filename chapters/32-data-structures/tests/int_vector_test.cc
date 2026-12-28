#include "int_vector.h"

#include <cstddef>
#include <format>
#include <sstream>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string ops;
};

struct Op {
  char name;
  int value;
};

// "p5 o"를 {'p', 5}, {'o', 0}으로 나눈다.
std::vector<Op> ParseOps(const std::string& text) {
  std::vector<Op> ops;
  std::istringstream in{text};
  std::string word;
  while (in >> word) {
    ops.push_back({word[0], word.size() > 1 ? std::stoi(word.substr(1)) : 0});
  }
  return ops;
}

}  // namespace

int main() {
  const std::vector<Args> cases{
      {"+1"},
      {"+1 +2"},
      {"+1 +2 +3"},
      {"+1 +2 +3 +4 +5"},
      {"+5 -"},
      {"+5 - +6"},
      {"+1 +2 - - +3"},
      {"+1 +2 +3 - - - +4 +5"},
      {"+0 +0 +0 +0"},
      {"+-1 +-2 +-3"},
      {"+0 +1 +2 +3 +4 +5 +6 +7 +8 +9 +10 +11 +12 +13 +14 +15 +16"},
      {"+0 +1 +2 +3 +4 +5 +6 +7 +8 - - - - +99"},
      {"+22 +47 - - +47 +33 +-24 -"},
      {"+-1 +47 +39 +42 +25 +-10"},
      {"+-48 - +19 - +-2 +4"},
      {"+17 - +6 +20 - -"},
      {"+47 +-13 +3 +21 +-38 - +-13 - +42"},
      {"+4 +35 - - +13 +14 +-46 +45 +3 +-4 +39 +44 +6 +-37"},
      {"+16 +-3 +-47 +-11 +28 +0 +-29 +-49"},
      {"+19 +20 - +23 +-16 +27 +-50 +44 +-34"}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    int step{1};
    bool ok{true};
    IntVector actual;
    std::vector<int> expected;
    std::size_t capacity{0};
    for (const Op& op : ParseOps(test.ops)) {
      if (op.name == '+') {
        actual.PushBack(op.value);
        expected.push_back(op.value);
        if (expected.size() > capacity) {
          capacity = capacity == 0 ? 1 : capacity * 2;
        }
      } else {
        actual.PopBack();
        expected.pop_back();
      }
      ok = actual.size() == expected.size() && actual.capacity() == capacity;
      for (std::size_t i{}; ok && i < expected.size(); ++i) {
        ok = actual.Get(i) == expected[i];
      }
      if (!ok) {
        break;
      }
      ++step;
    }
    if (!ok) {
      std::cout << std::format(
          "case {}: \"{}\"의 {}번째 operation에서 다르다\n", number, test.ops,
          step);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
