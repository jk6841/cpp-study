#include <format>
#include <iostream>
#include <optional>
#include <string>
#include <variant>

int main() {
  std::optional<int> age;
  std::cout << std::format("나이: {}\n", age.value_or(0));
  age = 20;
  if (age.has_value()) {
    std::cout << std::format("나이: {}\n", *age);
  }

  std::variant<int, std::string> id{7};
  id = std::string{"A-7"};
  if (const std::string * text{std::get_if<std::string>(&id)};
      text != nullptr) {
    std::cout << std::format("id: {}\n", *text);
  }
}
