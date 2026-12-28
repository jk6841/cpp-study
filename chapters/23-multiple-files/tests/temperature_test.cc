#include "temperature.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int celsius;
  int fahrenheit;
  bool freezing;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {0, 32, true},    {100, 212, false},  {-40, -40, true},
      {37, 98, false},  {1, 33, false},     {-1, 31, true},
      {5, 41, false},   {-5, 23, true},     {10, 50, false},
      {20, 68, false},  {25, 77, false},    {30, 86, false},
      {-10, 14, true},  {-18, 0, true},     {50, 122, false},
      {99, 210, false}, {-273, -459, true}, {4, 39, false},
      {13, 55, false},  {1000, 1832, false}};
  int failures{};
  for (const Args& test : cases) {
    const int fahrenheit{temperature::ToFahrenheit(test.celsius)};
    const bool freezing{temperature::IsFreezing(test.celsius)};
    if (fahrenheit != test.fahrenheit || freezing != test.freezing) {
      std::cout << std::format("{}도: 기대 {} {}, 실제 {} {}\n", test.celsius,
                               test.fahrenheit, test.freezing, fahrenheit,
                               freezing);
      ++failures;
    }
  }
  return Report(cases.size(), failures);
}
