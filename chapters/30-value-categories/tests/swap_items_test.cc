#include "swap_items.h"

#include <format>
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
      {1, 2},   {2, 1},     {0, 1},       {1, 0},  {5, 9},   {9, 5},  {3, 3},
      {10, 20}, {100, 200}, {7, 8},       {8, 7},  {4, 0},   {0, 4},  {11, 22},
      {99, 1},  {1, 99},    {1000, 2000}, {6, 13}, {31, 30}, {50, 60}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    Item a{test.a};
    Item b{test.b};
    Item::copies = 0;
    SwapItems(a, b);
    if (a.id != test.b || b.id != test.a || Item::copies != 0) {
      std::cout << std::format("case {}: ({}, {}): 실제 ({}, {}), 복사 {}번\n",
                               number, test.a, test.b, a.id, b.id,
                               Item::copies);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
