#include <format>
#include <iostream>
#include <vector>

int main() {
  std::vector<int> scores{90, 75, 82};
  scores.push_back(100);

  std::cout << std::format("개수: {}, 첫 값: {}\n", scores.size(), scores[0]);

  int total{};
  for (const int score : scores) {
    total += score;
  }
  std::cout << std::format("합: {}\n", total);
}
