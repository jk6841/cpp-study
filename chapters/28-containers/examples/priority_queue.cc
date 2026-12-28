#include <functional>
#include <iostream>
#include <queue>
#include <vector>

int main() {
  std::priority_queue<int> largest_first;
  std::priority_queue<int, std::vector<int>, std::greater<int>> smallest_first;
  for (const int value : {3, 1, 4, 1, 5}) {
    largest_first.push(value);
    smallest_first.push(value);
  }
  std::cout << largest_first.top() << ' ' << smallest_first.top() << '\n';
  while (!largest_first.empty()) {
    std::cout << largest_first.top() << ' ';
    largest_first.pop();
  }
  std::cout << '\n';
}
