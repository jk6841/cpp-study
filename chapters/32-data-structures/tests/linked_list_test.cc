#include "linked_list.h"

#include <algorithm>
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
  const std::vector<Args> cases{{"f1"},
                                {"b1"},
                                {"f1 f2 f3"},
                                {"b1 b2 b3"},
                                {"r1"},
                                {"f1 r1"},
                                {"b1 b2 b3 r2"},
                                {"b1 b2 b3 r1 b4"},
                                {"b1 b2 b3 r3 f0"},
                                {"b5 b5 b5 r5"},
                                {"f1 b2 r9"},
                                {"b1 r1 r1 b2"},
                                {"f0 b1 r2 b4 f4"},
                                {"r1 b3 r4 b4 b4"},
                                {"f0 b3 b3 b4 f4 f1 f0 f2 f1"},
                                {"r2 r4 f3 b4 b4 b2 b1 b3 r4 f3 b3 r4 b3"},
                                {"b4 r4 r3 b1 b1 r2 b2 b4 r4 r4 r3 b1"},
                                {"r2 r4 f2 r0 f0 f4 r0 b4 f0 r1 b1 f0"},
                                {"r0 f2 b1 f0 f0 f0 f0 b2 f1 r1 r0"},
                                {"r0 f1 f0 b4 r0 b2 b0 b3 r4 r0 b3"}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    int step{1};
    bool ok{true};
    LinkedList actual;
    std::vector<int> expected;
    for (const Op& op : ParseOps(test.ops)) {
      if (op.name == 'f') {
        actual.PushFront(op.value);
        expected.insert(expected.begin(), op.value);
      } else if (op.name == 'b') {
        actual.PushBack(op.value);
        expected.push_back(op.value);
      } else {
        const auto found{std::find(expected.begin(), expected.end(), op.value)};
        const bool exists{found != expected.end()};
        if (exists) {
          expected.erase(found);
        }
        ok = actual.Remove(op.value) == exists;
      }
      ok = ok && actual.ToVector() == expected;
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
