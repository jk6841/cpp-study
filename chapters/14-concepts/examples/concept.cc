#include <concepts>
#include <format>
#include <iostream>

namespace {

template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
T Twice(T value) {
  return value * 2;
}

}  // namespace

int main() {
  std::cout << std::format("{} {}\n", Twice(3), Twice(1.5));
  // Twice("hi");  // Number가 아니라서 compile error
}
