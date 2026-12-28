#include <iostream>

struct Point {
  int x;
  int y;
};

Point operator+(Point left, Point right) {
  return {left.x + right.x, left.y + right.y};
}

std::ostream& operator<<(std::ostream& out, Point point) {
  return out << '(' << point.x << ", " << point.y << ')';
}

int main() {
  const Point a{1, 2};
  const Point b{3, 4};
  std::cout << a + b << '\n';
}
