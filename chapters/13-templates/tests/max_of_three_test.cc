#include "max_of_three.h"

#include <algorithm>
#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int a;
  int b;
  int c;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {1, 2, 3},    {3, 2, 1},      {2, 3, 1},     {1, 1, 1},    {0, 0, 1},
      {0, 1, 0},    {1, 0, 0},      {-1, -2, -3},  {-3, -2, -1}, {5, 5, 4},
      {4, 5, 5},    {5, 4, 5},      {100, 99, 98}, {-5, 0, 5},   {7, 7, 7},
      {10, -10, 0}, {1000, 1, 999}, {-1, -1, 0},   {2, 8, 4},    {9, 3, 6}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int expected{std::max({test.a, test.b, test.c})};
    const int as_int{MaxOfThree(test.a, test.b, test.c)};
    // 같은 값을 0.5 키워 double로, "v"를 붙여 string으로도 확인한다.
    const double as_double{
        MaxOfThree(test.a + 0.5, test.b + 0.5, test.c + 0.5)};
    const std::string x{"v" + std::to_string(test.a)};
    const std::string y{"v" + std::to_string(test.b)};
    const std::string z{"v" + std::to_string(test.c)};
    const std::string as_string{MaxOfThree(x, y, z)};
    if (as_int != expected || as_double != expected + 0.5 ||
        as_string != std::max({x, y, z})) {
      std::cout << std::format(
          "case {}: ({}, {}, {}): 기대 {}, 실제 {} {} {}\n", number, test.a,
          test.b, test.c, expected, as_int, as_double, as_string);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
