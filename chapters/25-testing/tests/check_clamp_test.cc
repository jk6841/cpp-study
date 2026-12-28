#include "check_clamp.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <vector>

#include "run_cases.h"

// 아래 구현 중 일부는 일부러 틀리게 만들었다. 풀기 전에는 읽지 않는다.
namespace {

struct Implementation {
  bool correct;
  ClampFunction function;
};

}  // namespace

int main() {
  const std::vector<Implementation> implementations{
      {true,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         if (v < low) {
           return low;
         }
         if (v > high) {
           return high;
         }
         return v;
       }},
      {false, []([[maybe_unused]] int v, [[maybe_unused]] int low,
                 [[maybe_unused]] int high) { return v; }},
      {false, []([[maybe_unused]] int v, [[maybe_unused]] int low,
                 [[maybe_unused]] int high) { return low; }},
      {false, []([[maybe_unused]] int v, [[maybe_unused]] int low,
                 [[maybe_unused]] int high) { return high; }},
      {false, []([[maybe_unused]] int v, [[maybe_unused]] int low,
                 [[maybe_unused]] int high) { return v < low ? low : v; }},
      {false, []([[maybe_unused]] int v, [[maybe_unused]] int low,
                 [[maybe_unused]] int high) { return v > high ? high : v; }},
      {false,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         if (v < low) {
           return high;
         }
         if (v > high) {
           return low;
         }
         return v;
       }},
      {false,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) { return v < low || v > high ? low : v; }},
      {false,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         return v < low || v > high ? high : v;
       }},
      {false,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         if (v <= low) {
           return low + 1;
         }
         return v > high ? high : v;
       }},
      {false,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         if (v >= high) {
           return high - 1;
         }
         return v < low ? low : v;
       }},
      {false,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) { return v < low || v > high ? 0 : v; }},
      {true,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         return v <= low ? low : (v >= high ? high : v);
       }},
      {false,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         if (low == high) {
           return v;
         }
         return v < low ? low : (v > high ? high : v);
       }},
      {false,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         if (v < 0) {
           return low;
         }
         return v > high ? high : (v < low ? low : v);
       }},
      {false,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         return v > high ? high : (v < low ? low : (v == 0 ? low : v));
       }},
      {true,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         return std::max(low, std::min(v, high));
       }},
      {false,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         return std::min(low, std::max(v, high));
       }},
      {false,
       []([[maybe_unused]] int v, [[maybe_unused]] int low,
          [[maybe_unused]] int high) {
         return v < low ? low : (v > high + 1 ? high : v);
       }},
      {false, []([[maybe_unused]] int v, [[maybe_unused]] int low,
                 [[maybe_unused]] int high) {
         return v < low - 1 ? low : (v > high ? high : v);
       }}};
  int failures{};
  int number{1};
  for (const Implementation& implementation : implementations) {
    const bool accepted{CheckClamp(implementation.function)};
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
