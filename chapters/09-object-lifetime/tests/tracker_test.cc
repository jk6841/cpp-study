#include "tracker.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string commands;  // + 생성, c 복사, - 소멸
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {"", 0},       {"+", 1},      {"+-", 0},        {"++", 2},
      {"++-", 1},    {"++--", 0},   {"+++", 3},       {"+++---", 0},
      {"+c", 2},     {"+cc", 3},    {"+cc-", 2},      {"+cc---", 0},
      {"++c-+", 3},  {"+-+-+-", 0}, {"+-+", 1},       {"++++++++", 8},
      {"+c-c-c", 2}, {"+++c--", 2}, {"+cccccccc", 9}, {"++--++c", 3}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    int alive{};
    int inside{};
    {
      std::vector<Tracker> trackers;
      trackers.reserve(32);
      for (const char command : test.commands) {
        if (command == '+') {
          trackers.emplace_back(alive);
        } else if (command == 'c') {
          trackers.push_back(trackers.back());
        } else {
          trackers.pop_back();
        }
      }
      inside = alive;
    }
    if (inside != test.expected || alive != 0) {
      std::cout << std::format(
          "case {}: \"{}\": 기대 안 {} 밖 0, 실제 안 {} 밖 {}\n", number,
          test.commands, test.expected, inside, alive);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
