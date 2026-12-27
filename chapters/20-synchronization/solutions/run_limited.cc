#include "run_limited.h"

#include <semaphore>
#include <thread>
#include <vector>

void RunLimited(int count, int limit, const std::function<void(int)>& task) {
  std::counting_semaphore<64> slots{limit};
  std::vector<std::jthread> threads;
  for (int i{}; i < count; ++i) {
    slots.acquire();  // 빈 자리가 생길 때까지 기다린다.
    threads.emplace_back([&slots, &task, i] {
      task(i);
      slots.release();
    });
  }
}
