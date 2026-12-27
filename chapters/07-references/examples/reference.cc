#include <format>
#include <iostream>

namespace {

void AddOneToCopy(int number) { ++number; }
void AddOneToOriginal(int& number) { ++number; }

}  // namespace

int main() {
  int count{10};
  AddOneToCopy(count);
  std::cout << std::format("copy 뒤: {}\n", count);
  AddOneToOriginal(count);
  std::cout << std::format("reference 뒤: {}\n", count);
}
