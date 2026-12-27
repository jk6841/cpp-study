#include "read_or.h"

#include <format>
#include <memory>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int value;
  bool alive;
  int fallback;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {1, true, 9},      {1, false, 9},         {0, true, 5},
      {0, false, 5},     {5, true, 0},          {5, false, 0},
      {-1, true, 1},     {-1, false, 1},        {10, true, 10},
      {10, false, -10},  {100, true, -1},       {100, false, -1},
      {42, true, 7},     {42, false, 7},        {7, true, 42},
      {7, false, 42},    {2147483647, true, 3}, {3, false, 2147483647},
      {-500, true, 500}, {500, false, -500}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    auto owner{std::make_shared<int>(test.value)};
    const std::weak_ptr<int> weak{owner};
    if (!test.alive) {
      owner.reset();
    }
    const int actual{ReadOr(weak, test.fallback)};
    const int expected{test.alive ? test.value : test.fallback};
    if (actual != expected) {
      std::cout << std::format(
          "case {}: 값 {}, 살아 있음 {}: 기대 {}, 실제 {}\n", number,
          test.value, test.alive, expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
