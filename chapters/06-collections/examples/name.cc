#include <format>
#include <iostream>
#include <string>

int main() {
  const std::string first{"Ada"};
  const std::string full{first + " Lovelace"};

  std::cout << std::format("{} ({}글자)\n", full, full.size());
  for (const char letter : first) {
    std::cout << letter << '.';
  }
  std::cout << '\n';
}
