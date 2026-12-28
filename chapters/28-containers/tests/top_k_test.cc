#include "top_k.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  int k;
  std::vector<int> expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, 0, {}},
      {{}, 3, {}},
      {{1}, 0, {}},
      {{1}, 1, {1}},
      {{1}, 5, {1}},
      {{1, 2}, 1, {2}},
      {{2, 1}, 1, {2}},
      {{1, 2, 3}, 2, {3, 2}},
      {{3, 1, 2}, 3, {3, 2, 1}},
      {{5, 5, 5}, 2, {5, 5}},
      {{1, 5, 5, 2}, 2, {5, 5}},
      {{-1, -2, -3}, 1, {-1}},
      {{-1, -2, -3}, 3, {-1, -2, -3}},
      {{0, 10, -10}, 2, {10, 0}},
      {{4, 8, 15, 16, 23, 42}, 3, {42, 23, 16}},
      {{9, 7, 5, 3, 1}, 4, {9, 7, 5, 3}},
      {{1, 3, 5, 7, 9}, 4, {9, 7, 5, 3}},
      {{2, 2, 1, 1}, 3, {2, 2, 1}},
      {{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19},
       5,
       {19, 18, 17, 16, 15}},
      {{100, -100, 50}, 10, {100, 50, -100}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> actual{TopK(test.values, test.k)};
    if (actual != test.expected) {
      std::cout << std::format("case {} TopK({}, {}): 기대 {}, 실제 {}\n",
                               number, ToString(test.values), test.k,
                               ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
