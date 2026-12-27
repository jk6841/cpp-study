#include "counter.h"

#include <format>
#include <thread>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int threads;
  int times;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{1, 0},    {1, 1},     {1, 10},   {2, 1},
                                {2, 100},  {3, 7},     {4, 1000}, {5, 5},
                                {6, 600},  {7, 70},    {8, 1000}, {2, 5000},
                                {4, 4},    {8, 1},     {10, 100}, {16, 50},
                                {3, 3333}, {1, 10000}, {12, 12},  {8, 2500}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    Counter counter;
    {
      std::vector<std::jthread> workers;
      for (int t{}; t < test.threads; ++t) {
        workers.emplace_back([&counter, &test] {
          for (int i{}; i < test.times; ++i) {
            counter.Add(2);
          }
          counter.Add(-1);
        });
      }
    }
    const int expected{test.threads * (test.times * 2 - 1)};
    if (counter.Value() != expected) {
      std::cout << std::format("case {}: thread {}개, {}번: 기대 {}, 실제 {}\n",
                               number, test.threads, test.times, expected,
                               counter.Value());
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
