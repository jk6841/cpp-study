#include <format>
#include <iostream>
#include <string>

namespace {

struct Student {
  std::string name;
  int score{};
};

}  // namespace

int main() {
  Student ada{.name = "Ada", .score = 90};
  ada.score += 5;
  std::cout << std::format("{}: {}점\n", ada.name, ada.score);
}
