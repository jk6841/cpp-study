#include <algorithm>
#include <format>
#include <iostream>
#include <vector>

int main() {
  const std::vector<int> scores{70, 95, 80, 60};
  const int limit{75};
  const auto passed{std::count_if(scores.begin(), scores.end(),
                                  [limit](int s) { return s >= limit; })};
  std::cout << std::format("통과 {}명\n", passed);
}
