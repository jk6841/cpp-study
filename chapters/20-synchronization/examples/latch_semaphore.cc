#include <format>
#include <iostream>
#include <latch>
#include <semaphore>
#include <thread>

int main() {
  std::latch ready{2};
  int first{};
  int second{};
  const std::jthread a{[&] {
    first = 1;
    ready.count_down();
  }};
  const std::jthread b{[&] {
    second = 2;
    ready.count_down();
  }};
  ready.wait();
  std::cout << std::format("{}\n", first + second);

  std::binary_semaphore signal{0};
  const std::jthread sender{[&signal] { signal.release(); }};
  signal.acquire();
  std::cout << "신호를 받았다\n";
}
