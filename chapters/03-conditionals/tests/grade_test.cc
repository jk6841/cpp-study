#include "grade.h"

#include <climits>
#include <format>
#include <iostream>
#include <iterator>

namespace {

struct Case {
  int score;
  char expected;
};

constexpr Case kCases[] = {
    {100, 'A'},     {99, 'A'},  {95, 'A'},  {91, 'A'},   {90, 'A'},
    {89, 'B'},      {85, 'B'},  {81, 'B'},  {80, 'B'},   {79, 'C'},
    {75, 'C'},      {71, 'C'},  {70, 'C'},  {69, 'D'},   {65, 'D'},
    {61, 'D'},      {60, 'D'},  {59, 'F'},  {50, 'F'},   {30, 'F'},
    {1, 'F'},       {0, 'F'},   {-1, '?'},  {-50, '?'},  {-100, '?'},
    {INT_MIN, '?'}, {101, '?'}, {110, '?'}, {1000, '?'}, {INT_MAX, '?'},
};

}  // namespace

int main() {
  int failures{};
  for (const Case& test : kCases) {
    const char actual{Grade(test.score)};
    if (actual != test.expected) {
      std::cout << std::format("Grade({}): 기대한 값 '{}', 실제 값 '{}'\n",
                               test.score, test.expected, actual);
      ++failures;
    }
  }
  std::cout << std::format("{}개 중 {}개 실패\n", std::size(kCases), failures);
  return failures == 0 ? 0 : 1;
}
