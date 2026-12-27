#include <format>
#include <iostream>
#include <string>

namespace {

template <typename T>
T Larger(const T& a, const T& b) {
  return a < b ? b : a;
}

}  // namespace

int main() {
  std::cout << std::format("{}\n", Larger(3, 7));
  std::cout << std::format("{}\n", Larger(2.5, 1.5));
  std::cout << std::format("{}\n",
                           Larger(std::string{"apple"}, std::string{"pear"}));
}
