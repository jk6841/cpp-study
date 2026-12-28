#include "check_abs.h"

#include <cstddef>
#include <format>
#include <vector>

#include "run_cases.h"

// 아래 구현 중 일부는 일부러 틀리게 만들었다. 풀기 전에는 읽지 않는다.
namespace {

struct Implementation {
  bool correct;
  AbsFunction function;
};

}  // namespace

int main() {
  const std::vector<Implementation> implementations{
      {true, []([[maybe_unused]] int x) { return x < 0 ? -x : x; }},
      {false, []([[maybe_unused]] int x) { return x; }},
      {false, []([[maybe_unused]] int x) { return -x; }},
      {false, []([[maybe_unused]] int x) { return x > 0 ? x : 0; }},
      {false, []([[maybe_unused]] int x) { return x < 0 ? -x : 0; }},
      {false, []([[maybe_unused]] int x) { return x <= 0 ? x : -x; }},
      {false,
       []([[maybe_unused]] int x) {
         if (x < 0) {
           return -x;
         }
         return x + 1;
       }},
      {false, []([[maybe_unused]] int x) { return x < -1 ? -x : x; }},
      {true,
       []([[maybe_unused]] int x) {
         if (x >= 0) {
           return x;
         }
         return -x;
       }},
      {false, []([[maybe_unused]] int x) { return x * x; }},
      {false,
       []([[maybe_unused]] int x) { return x == 0 ? 1 : (x < 0 ? -x : x); }},
      {false,
       []([[maybe_unused]] int x) {
         return x == -1000 ? x : (x < 0 ? -x : x);
       }},
      {false,
       []([[maybe_unused]] int x) {
         return x == 1000 ? -x : (x < 0 ? -x : x);
       }},
      {false, []([[maybe_unused]] int x) { return x < 0 ? -x - 1 : x; }},
      {false,
       []([[maybe_unused]] int x) { return x == 1 ? 0 : (x < 0 ? -x : x); }},
      {false,
       []([[maybe_unused]] int x) { return x == -1 ? -1 : (x < 0 ? -x : x); }},
      {false, []([[maybe_unused]] int x) { return x < 0 ? x * -2 : x; }},
      {false,
       []([[maybe_unused]] int x) {
         return x % 100 == 0 ? x : (x < 0 ? -x : x);
       }},
      {true, []([[maybe_unused]] int x) { return x > 0 ? x : x * -1; }},
      {true, []([[maybe_unused]] int x) { return x < 0 ? -(x + 1) + 1 : x; }}};
  int failures{};
  int number{1};
  for (const Implementation& implementation : implementations) {
    const bool accepted{CheckAbs(implementation.function)};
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
