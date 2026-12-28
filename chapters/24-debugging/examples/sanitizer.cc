#include <iostream>
#include <string>
#include <vector>

// 인자 없이 실행하면 정상이다. crash를 붙이면 범위 밖을 읽는다.
int main(int argc, char* argv[]) {
  const std::vector<int> values{1, 2, 3};
  std::size_t index{2};
  if (argc > 1 && std::string{argv[1]} == "crash") {
    index = 3;
  }
  std::cout << values[index] << '\n';
}
