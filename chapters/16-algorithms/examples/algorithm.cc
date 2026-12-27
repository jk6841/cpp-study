#include <algorithm>
#include <format>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
  std::vector<int> scores{70, 95, 80, 60};
  std::sort(scores.begin(), scores.end());
  std::cout << std::format("가장 낮은 점수 {}\n", scores.front());

  const auto found{std::find(scores.begin(), scores.end(), 80)};
  std::cout << std::format("80 있음: {}\n", found != scores.end());

  const int total{std::accumulate(scores.begin(), scores.end(), 0)};
  std::cout << std::format("합 {}\n", total);
}
