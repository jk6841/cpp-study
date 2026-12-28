#include <iostream>

// std::cerr는 program의 결과(std::cout)와 섞이지 않게 확인용 출력을 쓸 때 쓴다.
int Halves(int value) {
  int count{};
  while (value > 1) {
    value /= 2;
    ++count;
    std::cerr << "count=" << count << " value=" << value << '\n';
  }
  return count;
}

int main() { std::cout << Halves(20) << '\n'; }
