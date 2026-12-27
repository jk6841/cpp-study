#include <format>
#include <iostream>
#include <vector>

#include "run_cases.h"

// GCC 13에서는 #include를 모두 마친 뒤에 import한다.
import clamp;

namespace {

struct Args {
  int value;
  int low;
  int high;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {5, 0, 10, 5},       {-1, 0, 10, 0},     {11, 0, 10, 10},
      {0, 0, 10, 0},       {10, 0, 10, 10},    {1, 1, 1, 1},
      {0, 1, 1, 1},        {2, 1, 1, 1},       {-5, -10, -1, -5},
      {-11, -10, -1, -10}, {0, -10, -1, -1},   {100, 50, 60, 60},
      {55, 50, 60, 55},    {49, 50, 60, 50},   {7, -7, 7, 7},
      {-8, -7, 7, -7},     {8, -7, 7, 7},      {3, 3, 9, 3},
      {9, 3, 9, 9},        {1000, 0, 999, 999}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{Clamp(test.value, test.low, test.high)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {}: Clamp({}): 기대 {}, 실제 {}\n", number,
          std::format("{}, {}, {}", test.value, test.low, test.high),
          test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
