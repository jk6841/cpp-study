#include <format>
#include <iostream>
#include <vector>

#include "run_cases.h"

// GCC 13에서는 #include를 모두 마친 뒤에 import한다.
import digit_sum;

namespace {

struct Args {
  int number;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {0, 0},       {1, 1},          {9, 9},          {10, 1},
      {11, 2},      {19, 10},        {99, 18},        {100, 1},
      {101, 2},     {123, 6},        {999, 27},       {1000, 1},
      {1001, 2},    {4321, 10},      {55555, 25},     {100000, 1},
      {999999, 54}, {123456789, 45}, {2000000000, 2}, {2147483647, 46}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{DigitSum(test.number)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: DigitSum({}): 기대 {}, 실제 {}\n",
                               number, test.number, test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
