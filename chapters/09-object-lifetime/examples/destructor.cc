#include <iostream>
#include <string>

namespace {

class Noisy {
 public:
  explicit Noisy(const std::string& name) : name_{name} {
    std::cout << name_ << " 생성\n";
  }
  ~Noisy() { std::cout << name_ << " 소멸\n"; }

 private:
  std::string name_;
};

}  // namespace

int main() {
  const Noisy first{"first"};
  { const Noisy second{"second"}; }
  std::cout << "main 끝\n";
}
