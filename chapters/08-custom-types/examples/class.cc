#include <format>
#include <iostream>

namespace {

class Light {
 public:
  explicit Light(bool on) : on_{on} {}

  void Toggle() { on_ = !on_; }
  bool on() const { return on_; }

 private:
  bool on_;
};

}  // namespace

int main() {
  Light light{false};
  light.Toggle();
  std::cout << std::format("켜짐: {}\n", light.on());
}
