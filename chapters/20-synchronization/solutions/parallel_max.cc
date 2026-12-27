#include "parallel_max.h"

#include <atomic>
#include <thread>
#include <vector>

int ParallelMax(const std::vector<int>& values) {
  if (values.empty()) {
    return 0;
  }
  std::atomic<int> largest{values.front()};
  {
    std::vector<std::jthread> threads;
    for (const int value : values) {
      threads.emplace_back([&largest, value] {
        int current{largest.load()};
        // 실패하면 current에 새 값이 들어온다.
        while (current < value &&
               !largest.compare_exchange_weak(current, value)) {
        }
      });
    }
  }
  return largest.load();
}
