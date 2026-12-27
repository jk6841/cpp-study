#include "range.h"

#include <cstddef>
#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int first;
  int last;
  std::size_t limit;
  std::vector<int> expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{0, 0, 100, {}},
                                {0, 1, 100, {0}},
                                {0, 5, 100, {0, 1, 2, 3, 4}},
                                {1, 4, 100, {1, 2, 3}},
                                {5, 5, 100, {}},
                                {5, 3, 100, {}},
                                {-3, 3, 100, {-3, -2, -1, 0, 1, 2}},
                                {-5, -1, 100, {-5, -4, -3, -2}},
                                {10, 13, 100, {10, 11, 12}},
                                {7, 8, 100, {7}},
                                {100, 103, 100, {100, 101, 102}},
                                {-1, 1, 100, {-1, 0}},
                                {0, 10, 100, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}},
                                {3, 9, 100, {3, 4, 5, 6, 7, 8}},
                                {-10, -10, 100, {}},
                                {2, 3, 100, {2}},
                                {20, 25, 100, {20, 21, 22, 23, 24}},
                                {-2, 0, 100, {-2, -1}},
                                {50, 52, 100, {50, 51}},
                                {1, 11, 100, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    Generator<int> generator{Range(test.first, test.last)};
    std::vector<int> actual;
    // 끝나지 않는 generator에 대비해 최대 100개만 꺼낸다.
    while (actual.size() < test.limit && generator.Next()) {
      actual.push_back(generator.Value());
    }
    if (actual != test.expected) {
      std::cout << std::format("case {}: Range({}): 기대 {}, 실제 {}\n", number,
                               std::format("{}, {}", test.first, test.last),
                               ToString(test.expected), ToString(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
