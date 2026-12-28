#include "hash_set.h"

#include <cstddef>
#include <format>
#include <set>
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
      {"i1"},
      {"c1"},
      {"e1"},
      {"i1 i1"},
      {"i1 c1 e1 c1 e1"},
      {"i1 i9 i17 c9 e9 c1 c17"},
      {"i-1 c-1 i-9 c-9 e-1 c-9"},
      {"i0 i8 i16 e8 c0 c8 c16"},
      {"i-2147483648 c-2147483648 i2147483647 c2147483647"},
      {"c-1 e16 i-1 i-9 e7 i1 c7 i-1"},
      {"i-9 c7 i0 c7 c-1 c9 i0 i16 c-1"},
      {"c-9 c7 i9 e7 e16 i1 c7 i-1 i16 c16 c0 i-1 e1"},
      {"c0 c9 c1 c-1 i1 c1 i8 i7 e-9 i8 i7 c-9"},
      {"c8 i9 i7 i16 c0 c9 i8 i8 i16 i8"},
      {"c-1 e1 e1 i-9 i-9 i0 i16 i8 i-1 c9"},
      {"e1 i16 e16 i1 e16 i9 i16 i-9"},
      {"c7 i1 i9 c0 c-9"},
      {"i9 i16 e-1 e1 i8 c16 c9 i7 c9 e-1"},
      {"i-9 e0 c-9 i16 e9 e1 i1 i-9 c-1"},
      {"e1 i1 i8 e16 i-1 i-1 e7 i-9 c-1 i7 c-1"}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    int step{1};
    bool ok{true};
    HashSet actual;
    std::set<int> expected;
    for (const Op& op : ParseOps(test.ops)) {
      if (op.name == 'i') {
        const bool added{expected.insert(op.value).second};
        ok = actual.Insert(op.value) == added;
      } else if (op.name == 'e') {
        const bool removed{expected.erase(op.value) > 0};
        ok = actual.Erase(op.value) == removed;
      } else {
        ok = actual.Contains(op.value) == expected.contains(op.value);
      }
      ok = ok && actual.size() == expected.size();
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
