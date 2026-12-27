#include <format>
#include <iostream>
#include <mutex>
#include <thread>

int main() {
  std::mutex mutex;
  int count{};
  auto work{[&mutex, &count] {
    for (int i{}; i < 1000; ++i) {
      const std::lock_guard<std::mutex> lock{mutex};
      ++count;
    }
  }};
  {
    const std::jthread first{work};
    const std::jthread second{work};
  }
  std::cout << std::format("{}\n", count);
}
