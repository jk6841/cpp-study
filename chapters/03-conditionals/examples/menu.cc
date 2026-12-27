#include <iostream>

int main() {
  char menu{};
  std::cout << "a: 추가, d: 삭제, q: 종료\n";
  std::cin >> menu;

  switch (menu) {
    case 'a':
      std::cout << "추가를 골랐습니다.\n";
      break;
    case 'd':
      std::cout << "삭제를 골랐습니다.\n";
      break;
    case 'q':
      std::cout << "종료합니다.\n";
      break;
    default:
      std::cout << "알 수 없는 메뉴입니다.\n";
      break;
  }
}
