#include "digits.h"

#include <cstddef>
#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int number;
  std::size_t limit;
  std::vector<int> expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {0, 100, {0}},
      {1, 100, {1}},
      {5, 100, {5}},
      {9, 100, {9}},
      {10, 100, {0, 1}},
      {11, 100, {1, 1}},
      {42, 100, {2, 4}},
      {99, 100, {9, 9}},
      {100, 100, {0, 0, 1}},
      {101, 100, {1, 0, 1}},
      {123, 100, {3, 2, 1}},
      {907, 100, {7, 0, 9}},
      {1000, 100, {0, 0, 0, 1}},
      {1234, 100, {4, 3, 2, 1}},
      {54321, 100, {1, 2, 3, 4, 5}},
      {100000, 100, {0, 0, 0, 0, 0, 1}},
      {777777, 100, {7, 7, 7, 7, 7, 7}},
      {120034, 100, {4, 3, 0, 0, 2, 1}},
      {999999999, 100, {9, 9, 9, 9, 9, 9, 9, 9, 9}},
      {2147483647, 100, {7, 4, 6, 3, 8, 4, 7, 4, 1, 2}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    Generator<int> generator{Digits(test.number)};
    std::vector<int> actual;
    // 끝나지 않는 generator에 대비해 최대 100개만 꺼낸다.
    while (actual.size() < test.limit && generator.Next()) {
      actual.push_back(generator.Value());
    }
    if (actual != test.expected) {
      std::cout << std::format("case {}: Digits({}): 기대 {}, 실제 {}\n",
                               number, test.number, ToString(test.expected),
                               ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
