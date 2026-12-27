#include "share.h"

#include <format>
#include <memory>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int value;
  int count;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {1, 0},   {1, 1},  {1, 2},    {2, 3},   {0, 1},   {0, 5}, {-1, 4},
      {10, 10}, {5, -1}, {5, -100}, {100, 7}, {7, 100}, {3, 3}, {42, 8},
      {9, 16},  {-5, 2}, {1, 32},   {2, 50},  {123, 6}, {8, 0}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const auto value{std::make_shared<int>(test.value)};
    const std::vector<std::shared_ptr<int>> owners{Share(value, test.count)};
    const int expected{test.count > 0 ? test.count : 0};
    bool same{true};
    for (const std::shared_ptr<int>& owner : owners) {
      same = same && owner == value;
    }
    if (static_cast<int>(owners.size()) != expected || !same ||
        value.use_count() != expected + 1) {
      std::cout << std::format(
          "case {}: Share({}, {}): 기대 {}개, 실제 {}개, 같은 값 {}, "
          "use_count {}\n",
          number, test.value, test.count, expected, owners.size(), same,
          value.use_count());
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
