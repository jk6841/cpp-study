#include <format>
#include <iostream>
#include <string>

namespace {

template <typename T>
class Box {
 public:
  explicit Box(const T& value) : value_{value} {}
  const T& Value() const { return value_; }

 private:
  T value_;
};

}  // namespace

int main() {
  const Box<int> number{7};
  const Box<std::string> word{"seven"};
  std::cout << std::format("{} {}\n", number.Value(), word.Value());
}
