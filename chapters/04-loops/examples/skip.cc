#include <iostream>

int main() {
  for (int i{1}; i <= 10; ++i) {
    if (i % 3 == 0) {
      continue;  // 이번 차례만 건너뛴다.
    }
    if (i > 7) {
      break;  // 반복을 끝낸다.
    }
    std::cout << i << ' ';
  }
  std::cout << '\n';
}
