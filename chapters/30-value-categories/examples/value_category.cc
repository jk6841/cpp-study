#include <iostream>
#include <string>
#include <utility>

void Show(const std::string&) { std::cout << "const& (복사용)\n"; }
void Show(std::string&&) { std::cout << "&& (이동용)\n"; }

int main() {
  std::string name{"Ada"};
  Show(name);                  // 이름이 있으면 lvalue
  Show(std::string{"Grace"});  // 임시 object는 rvalue
  Show(std::move(name));       // std::move는 rvalue로 cast한다

  std::string&& reference{std::string{"Linus"}};
  Show(reference);  // 이름이 있으므로 lvalue
}
