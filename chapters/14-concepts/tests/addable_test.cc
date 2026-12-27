#include "addable.h"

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
      {"int", IsAddable<int>(), true},
      {"double", IsAddable<double>(), true},
      {"float", IsAddable<float>(), true},
      {"long", IsAddable<long>(), true},
      {"std::string", IsAddable<std::string>(), true},
      {"unsigned int", IsAddable<unsigned int>(), true},
      {"long long", IsAddable<long long>(), true},
      {"char", IsAddable<char>(), false},
      {"bool", IsAddable<bool>(), false},
      {"short", IsAddable<short>(), false},
      {"int*", IsAddable<int*>(), false},
      {"std::vector<int>", IsAddable<std::vector<int>>(), false},
      {"Money", IsAddable<Money>(), true},
      {"Name", IsAddable<Name>(), false},
      {"Meter", IsAddable<Meter>(), false},
      {"unsigned char", IsAddable<unsigned char>(), false},
      {"signed char", IsAddable<signed char>(), false},
      {"char*", IsAddable<char*>(), false},
      {"unsigned long", IsAddable<unsigned long>(), true},
      {"long double", IsAddable<long double>(), true}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    if (test.actual != test.expected) {
      std::cout << std::format("case {}: IsAddable<{}>: 기대 {}, 실제 {}\n",
                               number, test.type, test.expected, test.actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
