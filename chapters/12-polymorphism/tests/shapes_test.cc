#include "shapes.h"

#include <format>
#include <memory>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int a;
  int b;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {1, 1},   {1, 2},   {2, 1},     {2, 3}, {3, 2},   {3, 3},     {4, 5},
      {5, 4},   {0, 0},   {0, 7},     {7, 0}, {10, 10}, {10, 3},    {3, 10},
      {100, 1}, {1, 100}, {100, 100}, {9, 9}, {12, 8},  {1000, 999}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::unique_ptr<Shape> rectangle{
        std::make_unique<Rectangle>(test.a, test.b)};
    const std::unique_ptr<Shape> triangle{
        std::make_unique<Triangle>(test.a, test.b)};
    const int rectangle_area{test.a * test.b};
    const int triangle_area{test.a * test.b / 2};
    if (rectangle->Area() != rectangle_area ||
        triangle->Area() != triangle_area) {
      std::cout << std::format(
          "case {}: ({}, {}): 기대 {} {}, 실제 {} {}\n", number, test.a, test.b,
          rectangle_area, triangle_area, rectangle->Area(), triangle->Area());
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
