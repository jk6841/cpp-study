#include <algorithm>
#include <format>
#include <iostream>
#include <vector>

int main() {
  std::vector<int> numbers{3, 1, 2};
  std::ranges::sort(numbers);  // begin, end를 적지 않는다.
  std::cout << std::format("{} {} {}\n", numbers[0], numbers[1], numbers[2]);
}
