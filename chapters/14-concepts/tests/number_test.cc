#include "number.h"

#include <cstddef>
#include <format>
#include <iostream>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string type;
  bool actual;
  bool expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {"int", IsNumber<int>(), true},
      {"long", IsNumber<long>(), true},
      {"long long", IsNumber<long long>(), true},
      {"short", IsNumber<short>(), true},
      {"unsigned int", IsNumber<unsigned int>(), true},
      {"float", IsNumber<float>(), true},
      {"double", IsNumber<double>(), true},
      {"long double", IsNumber<long double>(), true},
      {"std::size_t", IsNumber<std::size_t>(), true},
      {"unsigned char", IsNumber<unsigned char>(), true},
      {"bool", IsNumber<bool>(), false},
      {"char", IsNumber<char>(), false},
      {"std::string", IsNumber<std::string>(), false},
      {"int*", IsNumber<int*>(), false},
      {"std::vector<int>", IsNumber<std::vector<int>>(), false},
      {"wchar_t", IsNumber<wchar_t>(), false},
      {"char8_t", IsNumber<char8_t>(), false},
      {"double*", IsNumber<double*>(), false},
      {"std::nullptr_t", IsNumber<std::nullptr_t>(), false},
      {"unsigned short", IsNumber<unsigned short>(), true}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    if (test.actual != test.expected) {
      std::cout << std::format("case {}: IsNumber<{}>: 기대 {}, 실제 {}\n",
                               number, test.type, test.expected, test.actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
