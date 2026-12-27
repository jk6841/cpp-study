#include "roll_dice.h"

#include <algorithm>
#include <format>
#include <functional>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  unsigned int seed;
  int count;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {0U, 0},   {1U, 0},   {0U, 1},    {1U, 1},     {2U, 2},
      {3U, 5},   {4U, 10},  {5U, 20},   {42U, 6},    {42U, 100},
      {7U, 100}, {100U, 3}, {123U, 50}, {999U, 200}, {2026U, 12},
      {8U, 600}, {9U, 600}, {10U, 30},  {11U, 31},   {12345U, 1000}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::vector<int> rolls{RollDice(test.seed, test.count)};
    const bool size_ok{static_cast<int>(rolls.size()) == test.count};
    const bool range_ok{std::all_of(rolls.begin(), rolls.end(),
                                    [](int v) { return v >= 1 && v <= 6; })};
    const bool repeatable{rolls == RollDice(test.seed, test.count)};
    // 많이 굴리면 모두 같은 값만 나올 수 없다.
    const bool varied{test.count < 30 ||
                      std::adjacent_find(rolls.begin(), rolls.end(),
                                         std::not_equal_to<>{}) != rolls.end()};
    if (!size_ok || !range_ok || !repeatable || !varied) {
      std::cout << std::format(
          "case {}: RollDice({}, {}): 개수 {}, 범위 {}, 재현 {}, 변화 {}\n",
          number, test.seed, test.count, size_ok, range_ok, repeatable, varied);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
