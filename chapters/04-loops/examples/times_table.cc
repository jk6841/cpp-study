#include <format>
#include <iostream>

int main() {
  const int dan{7};
  for (int i{1}; i <= 9; ++i) {
    std::cout << std::format("{} x {} = {}\n", dan, i, dan * i);
  }
}
