#include <chrono>
#include <cstddef>
#include <iostream>
#include <vector>

constexpr std::size_t kSize{2000};

// by_row가 true면 옆 칸으로, false면 아래 칸으로 움직이며 더한다.
long long Sum(const std::vector<int>& grid, bool by_row) {
  long long total{};
  for (std::size_t i{}; i < kSize; ++i) {
    for (std::size_t j{}; j < kSize; ++j) {
      total += by_row ? grid[i * kSize + j] : grid[j * kSize + i];
    }
  }
  return total;
}

int main() {
  const std::vector<int> grid(kSize * kSize, 1);
  for (const bool by_row : {true, false}) {
    const auto start{std::chrono::steady_clock::now()};
    const long long total{Sum(grid, by_row)};
    const std::chrono::duration<double, std::milli> elapsed{
        std::chrono::steady_clock::now() - start};
    std::cout << (by_row ? "row: " : "column: ") << total << ", "
              << elapsed.count() << " ms\n";
  }
}
