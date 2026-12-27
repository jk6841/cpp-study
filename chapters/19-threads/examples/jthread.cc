#include <format>
#include <iostream>
#include <thread>

int main() {
  int left{};
  int right{};
  {
    const std::jthread first{[&left] { left = 1; }};
    const std::jthread second{[&right] { right = 2; }};
  }  // 두 thread가 끝날 때까지 기다린다.
  std::cout << std::format("{}\n", left + right);
}
