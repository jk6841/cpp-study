#include <iostream>
#include <string>
#include <utility>

void Show(const std::string&) { std::cout << "복사용\n"; }
void Show(std::string&&) { std::cout << "이동용\n"; }

template <typename T>
void WithoutForward(T&& value) {
  Show(value);  // 이름이 있으므로 늘 lvalue
}

template <typename T>
void WithForward(T&& value) {
  Show(std::forward<T>(value));  // 받은 그대로 넘긴다
}

int main() {
  WithoutForward(std::string{"a"});
  WithForward(std::string{"b"});
  const std::string name{"c"};
  WithForward(name);
}
