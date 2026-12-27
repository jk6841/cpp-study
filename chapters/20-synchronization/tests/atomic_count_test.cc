#include "atomic_count.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int size;
  int threads;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{0, 1},    {0, 4},     {1, 1},   {2, 1},
                                {2, 2},    {3, 4},     {10, 1},  {10, 3},
                                {11, 2},   {100, 4},   {101, 8}, {1000, 2},
                                {1001, 7}, {10000, 4}, {5, 16},  {64, 64},
                                {99, 9},   {50000, 8}, {7, 3},   {100000, 6}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::vector<int> values;
    int expected{};
    for (int i{}; i < test.size; ++i) {
      values.push_back(i * 3 - 5);
      expected += (i * 3 - 5) % 2 == 0 ? 1 : 0;
    }
    const int actual{CountEven(values, test.threads)};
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
