#include "parallel_sum.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int size;
  int step;
  int threads;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {0, 0, 1},    {0, 0, 4},     {1, 1, 1},     {1, 1, 4},
      {2, 1, 2},    {10, 1, 1},    {10, 1, 3},    {10, 1, 10},
      {10, 1, 16},  {100, 1, 4},   {100, 1, 7},   {1000, 1, 2},
      {1000, 1, 8}, {10000, 1, 4}, {5, -3, 2},    {100, -1, 5},
      {50, 7, 3},   {64, 2, 64},   {99999, 1, 6}, {100000, 100000, 8}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::vector<int> values;
    long long expected{};
    for (int i{1}; i <= test.size; ++i) {
      const int value{test.step == 100000 ? test.step : i * test.step};
      values.push_back(value);
      expected += value;
    }
    const long long actual{ParallelSum(values, test.threads)};
    if (actual != expected) {
      std::cout << std::format(
          "case {}: 원소 {}개, thread {}개: 기대 {}, 실제 {}\n", number,
          test.size, test.threads, expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
