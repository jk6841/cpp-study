#include <format>
#include <iostream>

int main() {
  int first{};
  int second{};
  int third{};
  std::cin >> first >> second >> third;

  const int sum{first + second + third};
  const double average{static_cast<double>(sum) / 3};
  std::cout << std::format("합계: {}\n평균: {:.2f}\n", sum, average);
}
