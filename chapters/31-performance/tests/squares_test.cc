#include "squares.h"

#include <cstddef>
#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int n;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{0},  {1},  {2},   {3},   {4},   {5},   {6},
                                {7},  {9},  {10},  {11},  {17},  {31},  {33},
                                {50}, {63}, {100}, {129}, {500}, {1000}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> actual{Squares(test.n)};
    const std::size_t size{static_cast<std::size_t>(test.n)};
    bool ok{actual.size() == size && actual.capacity() == size};
    for (int i{}; ok && i < test.n; ++i) {
      ok = actual[static_cast<std::size_t>(i)] == i * i;
    }
    if (!ok) {
      std::cout << std::format("case {}: n {}: size {}, capacity {}\n", number,
                               test.n, actual.size(), actual.capacity());
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
