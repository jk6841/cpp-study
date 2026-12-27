#include <atomic>
#include <format>
#include <iostream>
#include <thread>

int main() {
  std::atomic<int> count{};
  auto work{[&count] {
    for (int i{}; i < 1000; ++i) {
      ++count;  // 나눠지지 않는 한 번의 동작이다.
    }
  }};
  {
    const std::jthread first{work};
    const std::jthread second{work};
  }
  std::cout << std::format("{}\n", count.load());
}
