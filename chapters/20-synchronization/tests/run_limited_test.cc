#include "run_limited.h"

#include <atomic>
#include <chrono>
#include <format>
#include <thread>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int count;
  int limit;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {0, 1},  {1, 1},   {2, 1},   {5, 1},   {10, 1},  {2, 2},  {3, 2},
      {10, 2}, {4, 4},   {5, 4},   {20, 3},  {30, 5},  {8, 8},  {3, 64},
      {50, 7}, {64, 64}, {100, 4}, {17, 16}, {40, 10}, {100, 1}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::atomic<int> running{};
    std::atomic<int> peak{};
    std::atomic<int> calls{};
    std::atomic<int> index_sum{};
    RunLimited(test.count, test.limit, [&](int index) {
      const int now{++running};
      int seen{peak.load()};
      while (seen < now && !peak.compare_exchange_weak(seen, now)) {
      }
      std::this_thread::sleep_for(std::chrono::microseconds{200});
      index_sum += index;
      ++calls;
      --running;
    });
    const int expected_sum{test.count * (test.count - 1) / 2};
    if (calls != test.count || index_sum != expected_sum || peak > test.limit) {
      std::cout << std::format("case {}: ({}, {}): 호출 {}번, 동시 최대 {}개\n",
                               number, test.count, test.limit, calls.load(),
                               peak.load());
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
