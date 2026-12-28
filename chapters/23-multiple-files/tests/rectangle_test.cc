#include "rectangle.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int width;
  int height;
  int area;
  int perimeter;
  bool square;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {1, 1, 1, 4, true},           {2, 3, 6, 10, false},
      {3, 2, 6, 10, false},         {5, 5, 25, 20, true},
      {0, 0, 0, 0, true},           {0, 7, 0, 14, false},
      {7, 0, 0, 14, false},         {10, 1, 10, 22, false},
      {1, 10, 10, 22, false},       {4, 4, 16, 16, true},
      {6, 8, 48, 28, false},        {9, 9, 81, 36, true},
      {100, 100, 10000, 400, true}, {12, 5, 60, 34, false},
      {3, 3, 9, 12, true},          {2, 2, 4, 8, true},
      {8, 1, 8, 18, false},         {11, 13, 143, 48, false},
      {50, 20, 1000, 140, false},   {1000, 1000, 1000000, 4000, true}};
  int failures{};
  for (const Args& test : cases) {
    const Rectangle rectangle{test.width, test.height};
    if (rectangle.Area() != test.area ||
        rectangle.Perimeter() != test.perimeter ||
        rectangle.IsSquare() != test.square) {
      std::cout << std::format("Rectangle({}, {}): 기대 {} {} {}\n", test.width,
                               test.height, test.area, test.perimeter,
                               test.square);
      ++failures;
    }
  }
  return Report(cases.size(), failures);
}
