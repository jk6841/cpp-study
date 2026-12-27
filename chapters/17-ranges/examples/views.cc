#include <format>
#include <iostream>
#include <ranges>
#include <vector>

int main() {
  const std::vector<int> numbers{1, 2, 3, 4, 5, 6};

  auto result{numbers | std::views::filter([](int n) { return n % 2 == 0; }) |
              std::views::transform([](int n) { return n * n; })};

  for (const int n : result) {
    std::cout << std::format("{} ", n);
  }
  std::cout << '\n';

  for (const int n : std::views::iota(1, 4)) {
    std::cout << std::format("{} ", n);
  }
  std::cout << '\n';
}
