#include <format>
#include <iostream>

namespace {

void AddOne(int number) {
  ++number;  // 복사한 값만 바뀐다.
  std::cout << std::format("AddOne 안: {}\n", number);
}

}  // namespace

int main() {
  const int number{10};
  AddOne(number);
  std::cout << std::format("main: {}\n", number);
}
