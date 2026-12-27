#include <format>
#include <iostream>
#include <stdexcept>

namespace {

int Half(int number) {
  if (number % 2 != 0) {
    throw std::invalid_argument{"짝수가 아닙니다."};
  }
  return number / 2;
}

}  // namespace

int main() {
  try {
    std::cout << std::format("{}\n", Half(10));
    std::cout << std::format("{}\n", Half(3));
    std::cout << "여기는 실행되지 않습니다.\n";
  } catch (const std::invalid_argument& error) {
    std::cout << std::format("error: {}\n", error.what());
  }
}
