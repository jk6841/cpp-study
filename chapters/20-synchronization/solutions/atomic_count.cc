#include "atomic_count.h"

#include <atomic>
#include <cstddef>
#include <thread>
#include <vector>

int CountEven(const std::vector<int>& values, int thread_count) {
  std::atomic<int> count{};
  const std::size_t step{static_cast<std::size_t>(thread_count)};
  {
    std::vector<std::jthread> threads;
    for (std::size_t t{}; t < step; ++t) {
      threads.emplace_back([&values, &count, step, t] {
        for (std::size_t i{t}; i < values.size(); i += step) {
          if (values[i] % 2 == 0) {
            ++count;
          }
        }
      });
    }
  }
  return count.load();
}
