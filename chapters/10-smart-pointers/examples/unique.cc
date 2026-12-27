#include <format>
#include <iostream>
#include <memory>
#include <utility>

int main() {
  std::unique_ptr<int> first{std::make_unique<int>(5)};
  const std::unique_ptr<int> second{std::move(first)};

  std::cout << std::format("first는 비었다: {}\n", first == nullptr);
  std::cout << std::format("second의 값: {}\n", *second);
}
