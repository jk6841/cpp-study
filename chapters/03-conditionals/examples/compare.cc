#include <format>
#include <iostream>

int main() {
  const int age{20};
  const bool has_ticket{false};

  std::cout << std::format("age == 20: {}\n", age == 20);
  std::cout << std::format("age < 19: {}\n", age < 19);
  std::cout << std::format("성인이고 ticket 있음: {}\n",
                           age >= 19 && has_ticket);
  std::cout << std::format("성인이거나 ticket 있음: {}\n",
                           age >= 19 || has_ticket);
  std::cout << std::format("ticket 없음: {}\n", !has_ticket);
}
