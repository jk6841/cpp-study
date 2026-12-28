#include <iostream>
#include <span>
#include <vector>

// vector도 array도 받을 수 있다.
void Double(std::span<int> values) {
  for (int& value : values) {
    value *= 2;
  }
}

int main() {
  std::vector<int> numbers{1, 2, 3, 4};
  int scores[]{10, 20};
  Double(numbers);
  Double(scores);
  Double(std::span<int>{numbers}.first(2));
  for (const int number : numbers) {
    std::cout << number << ' ';
  }
  std::cout << '\n' << scores[0] << ' ' << scores[1] << '\n';
}
