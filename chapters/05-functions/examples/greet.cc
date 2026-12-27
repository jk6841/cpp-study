#include <iostream>

namespace {

// 돌려주는 값이 없으면 void를 쓴다.
void PrintLine() { std::cout << "----------\n"; }

}  // namespace

int main() {
  PrintLine();
  std::cout << "안녕, function!\n";
  PrintLine();
}
