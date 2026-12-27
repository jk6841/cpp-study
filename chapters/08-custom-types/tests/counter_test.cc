#include "counter.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string commands;  // + 증가, - 감소, 0 초기화
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {"", 0},         {"+", 1},           {"-", 0},
      {"++", 2},       {"+-", 0},          {"-+", 1},
      {"--+", 1},      {"+++", 3},         {"+++-", 2},
      {"+--", 0},      {"+--+", 1},        {"0", 0},
      {"++0", 0},      {"++0+", 1},        {"0-", 0},
      {"+0-+", 1},     {"++++++++++", 10}, {"+-+-+-", 0},
      {"---+++--", 1}, {"++0++0+++", 3}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    Counter counter;
    for (const char command : test.commands) {
      if (command == '+') {
        counter.Increment();
      } else if (command == '-') {
        counter.Decrement();
      } else {
        counter.Reset();
      }
    }
    if (counter.value() != test.expected) {
      std::cout << std::format("case {}: \"{}\": 기대 {}, 실제 {}\n", number,
                               test.commands, test.expected, counter.value());
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
