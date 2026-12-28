#include "ring_queue.h"

#include <cstddef>
#include <deque>
#include <format>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::size_t capacity;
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
      {1, "+1"},
      {1, "+1 -"},
      {2, "+1 +2 - -"},
      {3, "+1 +2 +3 +4"},
      {3, "+1 +2 +3 - +4 - - -"},
      {2, "- - +5 -"},
      {1, "+1 - +2 - +3 - +4 -"},
      {4, "+1 +2 +3 +4 - - +5 +6 - - - -"},
      {2, "+69 - +80 - +70 - - +81 +81"},
      {5, "+49 +85 +20 +38 - - - +17 - - - - - -"},
      {3, "+35 +89 +83 - +36 - +11 +52 - +15 - +35 +4 +9 - +33"},
      {5, "- - - +82 - +81"},
      {1, "- +70 - +48 - - - +94 +75 -"},
      {4, "- +46 - - +48 +87 +64 +34 - +83"},
      {2, "- - - +83 - +28 -"},
      {4, "- - - - - - +52 - - +91 - - +43 - +15"},
      {2, "+65 +55 +1 - +30 -"},
      {1, "- - +45 +25 - -"},
      {3, "+73 +34 - - +99 +99 +15 +61 - - - - +33 +42 +16 -"},
      {3, "+72 - - - - - +2"}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    RingQueue actual{test.capacity};
    std::deque<int> expected;
    int step{1};
    bool ok{true};
    for (const Op& op : ParseOps(test.ops)) {
      if (op.name == '+') {
        const bool fits{expected.size() < test.capacity};
        if (fits) {
          expected.push_back(op.value);
        }
        ok = actual.Push(op.value) == fits;
      } else {
        std::optional<int> front;
        if (!expected.empty()) {
          front = expected.front();
          expected.pop_front();
        }
        ok = actual.Pop() == front;
      }
      ok = ok && actual.size() == expected.size();
      if (!ok) {
        break;
      }
      ++step;
    }
    if (!ok) {
      std::cout << std::format(
          "case {}: capacity {}, \"{}\"의 {}번째 operation에서 다르다\n",
          number, test.capacity, test.ops, step);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
