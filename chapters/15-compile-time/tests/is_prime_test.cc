#include "is_prime.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int n;
  bool expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {-7, false}, {0, false},   {1, false},   {2, true},    {3, true},
      {4, false},  {5, true},    {9, false},   {11, true},   {15, false},
      {17, true},  {25, false},  {29, true},   {49, false},  {91, false},
      {97, true},  {100, false}, {121, false}, {7919, true}, {1000000, false}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const bool actual{IsPrimeForTest(test.n)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: IsPrime({}): 기대 {}, 실제 {}\n",
                               number, test.n, test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
