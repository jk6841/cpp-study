#include <array>
#include <format>
#include <iostream>

namespace {

consteval std::array<int, 5> MakeSquares() {
  std::array<int, 5> squares{};
  for (int i{}; i < 5; ++i) {
    squares[static_cast<std::size_t>(i)] = i * i;
  }
  return squares;
}

constexpr std::array<int, 5> kSquares{MakeSquares()};

}  // namespace

int main() {
  for (const int square : kSquares) {
    std::cout << std::format("{} ", square);
  }
  std::cout << '\n';
}
