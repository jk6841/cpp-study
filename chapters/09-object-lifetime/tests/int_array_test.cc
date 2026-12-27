#include "int_array.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int size;
  int base;
  int other_size;
};

bool Matches(const IntArray& array, int size, int base) {
  if (array.size() != size) {
    return false;
  }
  for (int i{}; i < size; ++i) {
    if (array.Get(i) != base + i) {
      return false;
    }
  }
  return true;
}

}  // namespace

int main() {
  const std::vector<Args> cases{
      {1, 1, 1},   {1, 5, 3},   {2, 1, 2},     {2, 7, 0},   {3, 1, 3},
      {3, -4, 1},  {4, 10, 8},  {5, 1, 2},     {5, 100, 5}, {8, 3, 4},
      {10, 1, 1},  {10, 9, 20}, {16, 2, 16},   {20, -1, 3}, {32, 4, 1},
      {50, 6, 50}, {100, 1, 0}, {100, 8, 101}, {7, 0, 7},   {1000, 11, 10}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    IntArray original{test.size};
    bool starts_at_zero{original.size() == test.size};
    for (int i{}; i < test.size; ++i) {
      starts_at_zero = starts_at_zero && original.Get(i) == 0;
      original.Set(i, test.base + i);
    }

    const IntArray copied{original};
    IntArray assigned{test.other_size};
    assigned = original;
    const IntArray& alias{assigned};
    assigned = alias;  // 자기 자신 대입
    original.Set(0, -12345);

    const bool copy_ok{Matches(copied, test.size, test.base)};
    const bool assign_ok{Matches(assigned, test.size, test.base)};
    if (!starts_at_zero || !copy_ok || !assign_ok) {
      std::cout << std::format(
          "case {}: IntArray({}): 처음 값 {}, 복사 {}, 대입 {}\n", number,
          test.size, starts_at_zero, copy_ok, assign_ok);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
