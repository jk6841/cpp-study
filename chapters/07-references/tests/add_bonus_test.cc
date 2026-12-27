#include "add_bonus.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> scores;
  int bonus;
  std::vector<int> expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, 5, {}},
                                {{0}, 0, {0}},
                                {{0}, 5, {5}},
                                {{50}, 10, {60}},
                                {{95}, 5, {100}},
                                {{95}, 6, {100}},
                                {{100}, 0, {100}},
                                {{100}, 1, {100}},
                                {{99}, 1, {100}},
                                {{98}, 1, {99}},
                                {{1, 2, 3}, 1, {2, 3, 4}},
                                {{90, 95, 100}, 5, {95, 100, 100}},
                                {{10, 20, 30}, 0, {10, 20, 30}},
                                {{0, 0, 0}, 100, {100, 100, 100}},
                                {{1, 100, 1}, 10, {11, 100, 11}},
                                {{99, 98, 97}, 3, {100, 100, 100}},
                                {{40, 60}, 40, {80, 100}},
                                {{5, 5, 5, 5}, 5, {10, 10, 10, 10}},
                                {{0, 50, 100}, 50, {50, 100, 100}},
                                {{77}, 23, {100}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::vector<int> scores{test.scores};
    AddBonus(scores, test.bonus);
    if (scores != test.expected) {
      std::cout << std::format("case {}: AddBonus({}, {}): 기대 {}, 실제 {}\n",
                               number, ToString(test.scores), test.bonus,
                               ToString(test.expected), ToString(scores));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
