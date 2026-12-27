#include <format>
#include <iostream>
#include <string>

namespace {

class Greeter {
 public:
  virtual ~Greeter() = default;
  virtual std::string Greet() const { return "Hello"; }
};

class KoreanGreeter : public Greeter {
 public:
  std::string Greet() const override { return "안녕"; }
};

void Print(const Greeter& greeter) {
  std::cout << std::format("{}\n", greeter.Greet());
}

}  // namespace

int main() {
  Print(Greeter{});
  Print(KoreanGreeter{});
}
