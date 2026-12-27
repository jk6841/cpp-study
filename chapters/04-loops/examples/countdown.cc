#include <iostream>

int main() {
  int count{3};
  while (count > 0) {
    std::cout << count << '\n';
    --count;
  }
  std::cout << "시작!\n";
}
