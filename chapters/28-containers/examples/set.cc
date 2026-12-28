#include <iostream>
#include <set>
#include <string>

int main() {
  std::set<std::string> names{"Bob", "Ada", "Bob"};
  std::cout << names.size() << '\n';  // 겹치는 값은 하나만 남는다.
  for (const std::string& name : names) {
    std::cout << name << ' ';  // 작은 것부터 나온다.
  }
  std::cout << '\n';
  std::cout << std::boolalpha << names.contains("Ada") << '\n';
}
