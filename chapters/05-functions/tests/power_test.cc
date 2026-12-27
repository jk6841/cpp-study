#include "power.h"

#include <climits>
#include <format>
#include <iterator>

#include "run_cases.h"

namespace {

struct Args {
  int base;
  int exponent;
  int expected;
};

constexpr Args kCases[] = {
    {2, 0, 1},     {2, 1, 2},           {2, 2, 4},   {2, 3, 8},
    {2, 10, 1024}, {2, 30, 1073741824}, {3, 4, 81},  {5, 3, 125},
    {7, 2, 49},    {10, 9, 1000000000}, {1, 0, 1},   {1, 1000, 1},
    {0, 0, 1},     {0, 1, 0},           {0, 5, 0},   {-1, 2, 1},
    {-1, 3, -1},   {-2, 3, -8},         {-3, 4, 81}, {INT_MAX, 1, INT_MAX}};

}  // namespace

int main() {
  int failures{};
  for (const Args& test : kCases) {
    const auto call = std::format("Power({}, {})", test.base, test.exponent);
    if (!ExpectEqual(call, Power(test.base, test.exponent), test.expected)) {
      ++failures;
    }
  }
  return Report(std::size(kCases), failures);
}
