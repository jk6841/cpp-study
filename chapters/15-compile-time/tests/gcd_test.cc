#include "gcd.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int a;
  int b;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {0, 0, 0},    {1, 0, 1},      {0, 1, 1},     {1, 1, 1},
      {2, 4, 2},    {4, 2, 2},      {12, 18, 6},   {18, 12, 6},
      {7, 13, 1},   {100, 75, 25},  {81, 27, 27},  {27, 81, 27},
      {17, 17, 17}, {1000, 10, 10}, {48, 180, 12}, {5, 0, 5},
      {0, 5, 5},    {270, 192, 6},  {99991, 1, 1}, {123456, 7890, 6}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{GcdForTest(test.a, test.b)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: Gcd({}): 기대 {}, 실제 {}\n", number,
                               std::format("{}, {}", test.a, test.b),
                               test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
