#include <iostream>
#include <string>
#include <unordered_map>

int main() {
  std::unordered_map<std::string, int> stock{{"apple", 3}};
  stock["apple"] += 2;
  ++stock["pear"];  // 없던 key는 0에서 시작한다.
  std::cout << stock["apple"] << ' ' << stock["pear"] << '\n';
  std::cout << stock.contains("kiwi") << '\n';
}
