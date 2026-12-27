#include <chrono>
#include <format>
#include <iostream>
#include <map>
#include <string>

int main() {
  std::map<std::string, int> ages{{"민수", 20}, {"지영", 22}};
  ages["하늘"] = 25;
  for (const auto& [name, age] : ages) {  // key 순서로 나온다.
    std::cout << std::format("{} {}\n", name, age);
  }

  const auto start{std::chrono::steady_clock::now()};
  long long sum{};
  for (int i{}; i < 1000000; ++i) {
    sum += i;
  }
  const auto elapsed{std::chrono::steady_clock::now() - start};
  std::cout << std::format("합 {}, 0초 이상: {}\n", sum, elapsed.count() >= 0);
}
