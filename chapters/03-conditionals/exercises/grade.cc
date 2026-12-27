#include <format>
#include <iostream>

int main() {
  int score{};
  std::cin >> score;

  // TODO: README의 표대로 출력한다.
  //       입력 실패와 0–100 밖의 값을 먼저 확인한다.
  std::cout << std::format("{}\n", score);
}
