#include "check_leap_year.h"

#include <cstddef>
#include <format>
#include <vector>

#include "run_cases.h"

// 아래 구현 중 일부는 일부러 틀리게 만들었다. 풀기 전에는 읽지 않는다.
namespace {

struct Implementation {
  bool correct;
  LeapYearFunction function;
};

}  // namespace

int main() {
  const std::vector<Implementation> implementations{
      {true,
       []([[maybe_unused]] int y) {
         return y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
       }},
      {false, []([[maybe_unused]] int y) { return y % 4 == 0; }},
      {false,
       []([[maybe_unused]] int y) { return y % 4 == 0 && y % 100 != 0; }},
      {false, []([[maybe_unused]] int y) { return y % 400 == 0; }},
      {false, []([[maybe_unused]] int y) { return false; }},
      {false, []([[maybe_unused]] int y) { return true; }},
      {false, []([[maybe_unused]] int y) { return y % 2 == 0; }},
      {false, []([[maybe_unused]] int y) { return y % 4 != 0; }},
      {false,
       []([[maybe_unused]] int y) { return y % 100 == 0 || y % 4 == 0; }},
      {false,
       []([[maybe_unused]] int y) { return y % 4 == 0 && y % 400 != 0; }},
      {false, []([[maybe_unused]] int y) { return y % 100 != 0; }},
      {true,
       []([[maybe_unused]] int y) {
         if (y % 100 == 0) {
           return y % 400 == 0;
         }
         return y % 4 == 0;
       }},
      {false,
       []([[maybe_unused]] int y) {
         return y % 4 == 0 && (y % 100 != 0 || y % 1000 == 0);
       }},
      {false,
       []([[maybe_unused]] int y) {
         return y % 8 == 0 && (y % 100 != 0 || y % 400 == 0);
       }},
      {false,
       []([[maybe_unused]] int y) {
         return y > 4 && (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0));
       }},
      {false,
       []([[maybe_unused]] int y) {
         return y % 4 == 0 && (y % 100 != 0 || y == 2000);
       }},
      {false,
       []([[maybe_unused]] int y) {
         return y % 400 == 0 || y % 4 == 0 || y % 100 == 0;
       }},
      {true,
       []([[maybe_unused]] int y) {
         if (y % 400 == 0) {
           return true;
         }
         if (y % 100 == 0) {
           return false;
         }
         return y % 4 == 0;
       }},
      {false,
       []([[maybe_unused]] int y) {
         return y % 4 == 0 && (y % 100 != 0 || y % 200 == 0);
       }},
      {false, []([[maybe_unused]] int y) {
         return y == 1 || y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
       }}};
  int failures{};
  int number{1};
  for (const Implementation& implementation : implementations) {
    const bool accepted{CheckLeapYear(implementation.function)};
    if (accepted != implementation.correct) {
      std::cout << std::format("구현 {}: {}\n", number,
                               implementation.correct
                                   ? "맞는 구현인데 false를 돌려줬다"
                                   : "틀린 구현인데 true를 돌려줬다");
      ++failures;
    }
    ++number;
  }
  return Report(implementations.size(), failures);
}
