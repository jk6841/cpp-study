#include <format>
#include <iostream>
#include <memory>
#include <vector>

namespace {

class Shape {
 public:
  virtual ~Shape() = default;
  virtual int Area() const = 0;  // 내용이 없는 pure virtual function
};

class Square : public Shape {
 public:
  explicit Square(int side) : side_{side} {}
  int Area() const override { return side_ * side_; }

 private:
  int side_;
};

}  // namespace

int main() {
  std::vector<std::unique_ptr<Shape>> shapes;
  shapes.push_back(std::make_unique<Square>(2));
  shapes.push_back(std::make_unique<Square>(3));

  for (const std::unique_ptr<Shape>& shape : shapes) {
    std::cout << std::format("넓이 {}\n", shape->Area());
  }
}
