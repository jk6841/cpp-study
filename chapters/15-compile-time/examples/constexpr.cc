#include <array>
#include <format>
#include <iostream>

namespace {

constexpr int Square(int n) { return n * n; }

}  // namespace

int main() {
  constexpr int kSide{4};
  std::array<int, Square(kSide)> board{};  // 크기를 compile할 때 안다.
  std::cout << std::format("칸 {}개\n", board.size());

  static_assert(Square(3) == 9);  // 틀리면 compile error

  int n{5};
  std::cout << std::format("{}\n", Square(n));  // 실행할 때도 부를 수 있다.
}
