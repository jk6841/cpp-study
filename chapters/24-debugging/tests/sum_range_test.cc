#include "sum_range.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int first;
  int last;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {1, 1, 1},     {1, 2, 3},    {1, 3, 6}, {1, 10, 55},     {0, 0, 0},
      {0, 5, 15},    {5, 5, 5},    {5, 4, 0}, {10, 1, 0},      {-3, 3, 0},
      {-5, -1, -15}, {-1, -1, -1}, {2, 4, 9}, {100, 100, 100}, {1, 100, 5050},
      {-10, 0, -55}, {7, 9, 24},   {0, 1, 1}, {3, 2, 0},       {50, 60, 605}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{SumRange(test.first, test.last)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: SumRange({}, {}): 기대 {}, 실제 {}\n",
                               number, test.first, test.last, test.expected,
                               actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
