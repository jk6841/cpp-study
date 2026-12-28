#include <cstddef>
#include <iostream>
#include <memory>

int main() {
  std::unique_ptr<int[]> data;
  std::size_t size{};
  std::size_t capacity{};
  for (int i{}; i < 6; ++i) {
    if (size == capacity) {
      capacity = capacity == 0 ? 1 : capacity * 2;
      auto bigger{std::make_unique<int[]>(capacity)};
      for (std::size_t j{}; j < size; ++j) {
        bigger[j] = data[j];
      }
      data = std::move(bigger);  // 이전 memory는 저절로 해제된다
    }
    data[size] = i * 10;
    ++size;
    std::cout << "size " << size << ", capacity " << capacity << '\n';
  }
}
