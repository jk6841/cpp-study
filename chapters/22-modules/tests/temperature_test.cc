#include <format>
#include <iostream>
#include <vector>

#include "run_cases.h"

// GCC 13에서는 #include를 모두 마친 뒤에 import한다.
import temperature;

namespace {

struct Args {
  int celsius;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{0, 32},    {5, 41},      {10, 50},  {15, 59},
                                {20, 68},   {25, 77},     {30, 86},  {35, 95},
                                {100, 212}, {-40, -40},   {-5, 23},  {-10, 14},
                                {45, 113},  {50, 122},    {55, 131}, {200, 392},
                                {-20, -4},  {1000, 1832}, {37, 98},  {1, 33}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{temperature::ToFahrenheit(test.celsius)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: ToFahrenheit({}): 기대 {}, 실제 {}\n",
                               number, test.celsius, test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
