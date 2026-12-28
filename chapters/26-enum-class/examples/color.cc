#include <iostream>

// 정해진 몇 가지 중 하나를 나타내는 type이다.
enum class Color { kRed, kGreen, kBlue };

const char* Name(Color color) {
  switch (color) {
    case Color::kRed:
      return "빨강";
    case Color::kGreen:
      return "초록";
    case Color::kBlue:
      return "파랑";
  }
  return "";
}

int main() {
  const Color color{Color::kGreen};
  std::cout << Name(color) << '\n';
  std::cout << "번호: " << static_cast<int>(color) << '\n';
}
