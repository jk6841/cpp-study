#include <format>
#include <iostream>

namespace {

int Add(int a, int b);  // declaration: 이런 function이 있다고 알린다.

}  // namespace

int main() {
  const int sum{Add(2, 3)};
  std::cout << std::format("2 + 3 = {}\n", sum);
  std::cout << std::format("1 + 2 + 3 = {}\n", Add(Add(1, 2), 3));
}

namespace {

int Add(int a, int b) {  // definition: 실제로 하는 일
  return a + b;
}

}  // namespace
