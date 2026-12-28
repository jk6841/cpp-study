#include "check_largest.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <vector>

#include "run_cases.h"

// 아래 구현 중 일부는 일부러 틀리게 만들었다. 풀기 전에는 읽지 않는다.
namespace {

struct Implementation {
  bool correct;
  LargestFunction function;
};

}  // namespace

int main() {
  const std::vector<Implementation> implementations{
      {true,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.empty()) {
           return 0;
         }
         int m{v.front()};
         for (const int x : v) {
           if (x > m) {
             m = x;
           }
         }
         return m;
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         return v.empty() ? 0 : v.front();
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         return v.empty() ? 0 : v.back();
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.empty()) {
           return 0;
         }
         int m{0};
         for (const int x : v) {
           if (x > m) {
             m = x;
           }
         }
         return m;
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.empty()) {
           return 0;
         }
         int m{v.front()};
         for (const int x : v) {
           if (x < m) {
             m = x;
           }
         }
         return m;
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.empty()) {
           return -1;
         }
         int m{v.front()};
         for (const int x : v) {
           if (x > m) {
             m = x;
           }
         }
         return m;
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         return static_cast<int>(v.size());
       }},
      {false, []([[maybe_unused]] const std::vector<int>& v) { return 0; }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.empty()) {
           return 0;
         }
         int m{v.front()};
         for (std::size_t i{}; i + 1 < v.size(); ++i) {
           m = std::max(m, v[i]);
         }
         return m;
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.size() < 2) {
           return v.empty() ? 0 : v[0];
         }
         int m{v[1]};
         for (std::size_t i{1}; i < v.size(); ++i) {
           m = std::max(m, v[i]);
         }
         return m;
       }},
      {true,
       []([[maybe_unused]] const std::vector<int>& v) {
         return v.empty() ? 0 : *std::max_element(v.begin(), v.end());
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.empty()) {
           return 0;
         }
         return std::max(v.front(), v.back());
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.size() < 2) {
           return v.empty() ? 0 : v[0];
         }
         return std::max(v[0], v[1]);
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.empty()) {
           return 0;
         }
         int m{v.front()};
         for (const int x : v) {
           if (x > m || x < -m) {
             m = x;
           }
         }
         return m;
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.empty()) {
           return 0;
         }
         int m{-100};
         for (const int x : v) {
           if (x > m) {
             m = x;
           }
         }
         return m;
       }},
      {true,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.empty()) {
           return 0;
         }
         int m{v.front()};
         for (const int x : v) {
           if (x >= m) {
             m = x;
           }
         }
         return m;
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         int sum{};
         for (const int x : v) {
           sum += x;
         }
         return sum;
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.empty()) {
           return 0;
         }
         int m{v.front()};
         for (std::size_t i{1}; i < v.size(); ++i) {
           if (v[i] > v[i - 1]) {
             m = v[i];
           }
         }
         return m;
       }},
      {false,
       []([[maybe_unused]] const std::vector<int>& v) {
         if (v.size() == 1) {
           return 0;
         }
         return v.empty() ? 0 : *std::max_element(v.begin(), v.end());
       }},
      {false, []([[maybe_unused]] const std::vector<int>& v) {
         if (v.empty()) {
           return 0;
         }
         const int m{*std::max_element(v.begin(), v.end())};
         return m < 0 ? 0 : m;
       }}};
  int failures{};
  int number{1};
  for (const Implementation& implementation : implementations) {
    const bool accepted{CheckLargest(implementation.function)};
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
