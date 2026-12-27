#include "days_between.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int y1;
  int m1;
  int d1;
  int y2;
  int m2;
  int d2;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {2026, 1, 1, 2026, 1, 1, 0},      {2026, 1, 1, 2026, 1, 2, 1},
      {2026, 1, 2, 2026, 1, 1, -1},     {2026, 1, 31, 2026, 2, 1, 1},
      {2026, 2, 28, 2026, 3, 1, 1},     {2024, 2, 28, 2024, 3, 1, 2},
      {2025, 12, 31, 2026, 1, 1, 1},    {2026, 1, 1, 2027, 1, 1, 365},
      {2024, 1, 1, 2025, 1, 1, 366},    {2000, 2, 28, 2000, 3, 1, 2},
      {1900, 2, 28, 1900, 3, 1, 1},     {2026, 3, 1, 2026, 2, 1, -28},
      {1970, 1, 1, 2026, 1, 1, 20454},  {2000, 1, 1, 1999, 12, 31, -1},
      {2026, 6, 15, 2026, 9, 15, 92},   {2026, 12, 25, 2027, 1, 5, 11},
      {2020, 2, 29, 2024, 2, 29, 1461}, {2026, 5, 5, 2026, 5, 5, 0},
      {2100, 2, 28, 2100, 3, 1, 1},     {1969, 12, 31, 1970, 1, 1, 1}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{
        DaysBetween(test.y1, test.m1, test.d1, test.y2, test.m2, test.d2)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {}: DaysBetween({}): 기대 {}, 실제 {}\n", number,
          std::format("{}-{}-{}, {}-{}-{}", test.y1, test.m1, test.d1, test.y2,
                      test.m2, test.d2),
          test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
