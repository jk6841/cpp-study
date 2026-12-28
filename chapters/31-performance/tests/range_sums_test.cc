#include "range_sums.h"

#include <cstddef>
#include <cstdint>
#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> values;
  std::vector<Range> queries;
  std::vector<std::int64_t> expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, {{0, 0}}, {0}},
      {{5}, {{0, 1}, {0, 1}}, {5, 5}},
      {{1, 2, 3}, {{0, 3}, {0, 3}, {0, 3}}, {6, 6, 6}},
      {{-1, -2, -3}, {{0, 3}}, {-6}},
      {{10, 0, 10}, {{0, 3}, {0, 3}}, {20, 20}},
      {{1, 1, 1, 1, 1}, {{0, 5}, {0, 5}, {0, 5}}, {5, 5, 5}},
      {{3, -3, 3, -3}, {{0, 4}}, {0}},
      {{100, 200, 300, 400}, {{0, 4}, {0, 4}}, {1000, 1000}},
      {{7, 8, 9}, {{0, 3}, {0, 3}, {0, 3}}, {24, 24, 24}},
      {{0, 0, 0}, {{0, 3}}, {0}},
      {{}, {{0, 0}, {0, 0}}, {0, 0}},
      {{5}, {{0, 0}, {1, 1}, {0, 1}}, {0, 0, 5}},
      {{1, 2, 3}, {{2, 2}}, {0}},
      {{-1, -2, -3}, {{2, 2}, {3, 3}}, {0, 0}},
      {{10, 0, 10}, {{2, 3}, {2, 3}, {3, 3}}, {10, 10, 0}},
      {{1, 1, 1, 1, 1}, {{5, 5}}, {0}},
      {{3, -3, 3, -3}, {{1, 1}, {2, 2}}, {0, 0}},
      {{100, 200, 300, 400}, {{4, 4}, {0, 1}, {1, 1}}, {0, 100, 0}},
      {{7, 8, 9}, {{2, 2}}, {0}},
      {{0, 0, 0}, {{3, 3}, {2, 2}}, {0, 0}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<std::int64_t> actual{
        RangeSums(test.values, test.queries)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: 값 {}, query {}개의 결과가 다르다\n",
                               number, ToString(test.values),
                               test.queries.size());
      ++failures;
    }
    ++number;
  }
  // 큰 case: 합이 int의 범위를 넘는다.
  constexpr int kCount{200000};
  const std::vector<int> values(static_cast<std::size_t>(kCount), 100000);
  const std::vector<Range> queries(static_cast<std::size_t>(kCount),
                                   {0, kCount});
  const std::vector<std::int64_t> expected(static_cast<std::size_t>(kCount),
                                           std::int64_t{100000} * kCount);
  if (RangeSums(values, queries) != expected) {
    std::cout << std::format("case {}: 값 {}개의 결과가 다르다\n", number,
                             kCount);
    ++failures;
  }
  return Report(cases.size() + 1, failures);
}
