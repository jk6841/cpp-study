#include "parallel_sum.h"

#include <cstddef>
#include <thread>
#include <vector>

long long ParallelSum(const std::vector<int>& values, int thread_count) {
  const std::size_t count{static_cast<std::size_t>(thread_count)};
  std::vector<long long> partial(count);
  {
    std::vector<std::jthread> threads;
    for (std::size_t t{}; t < count; ++t) {
      threads.emplace_back([&values, &partial, count, t] {
        for (std::size_t i{t}; i < values.size(); i += count) {
          partial[t] += values[i];
        }
      });
    }
  }  // jthread는 여기서 모두 join된다.
  long long total{};
  for (const long long sum : partial) {
    total += sum;
  }
  return total;
}
