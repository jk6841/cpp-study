#include <iostream>
#include <vector>

// 1, 2, 3점의 합을 구하려 했지만 첫 값을 빠뜨린다. debugger로 찾아본다.
int SumScores(const std::vector<int>& scores) {
  int total{};
  for (std::size_t i{1}; i < scores.size(); ++i) {
    total += scores[i];
  }
  return total;
}

int main() {
  const std::vector<int> scores{1, 2, 3};
  std::cout << SumScores(scores) << '\n';
}
