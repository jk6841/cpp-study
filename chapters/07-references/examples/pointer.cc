#include <format>
#include <iostream>

int main() {
  int score{90};
  int* pointer{&score};  // score의 주소를 담는다.

  *pointer = 100;  // 주소가 가리키는 값을 바꾼다.
  std::cout << std::format("score: {}\n", score);

  pointer = nullptr;  // 아무것도 가리키지 않는다.
  if (pointer == nullptr) {
    std::cout << "가리키는 값이 없습니다.\n";
  }
}
