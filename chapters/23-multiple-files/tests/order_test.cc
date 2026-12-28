#include "order.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> prices;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, 0},
      {{0}, 3000},
      {{1}, 3001},
      {{1000}, 4000},
      {{49999}, 52999},
      {{50000}, 50000},
      {{50001}, 50001},
      {{100000}, 100000},
      {{25000, 25000}, 50000},
      {{25000, 24999}, 52999},
      {{1, 2, 3}, 3006},
      {{10000, 20000}, 33000},
      {{10000, 20000, 30000}, 60000},
      {{5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000}, 50000},
      {{5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000}, 48000},
      {{49000, 999}, 52999},
      {{49000, 1000}, 50000},
      {{3000}, 6000},
      {{47000}, 50000},
      {{12345, 23456}, 38801}};
  int failures{};
  for (const Args& test : cases) {
    const int actual{Total(test.prices)};
    if (actual != test.expected) {
      std::cout << std::format("Total({}): 기대 {}, 실제 {}\n",
                               ToString(test.prices), test.expected, actual);
      ++failures;
    }
  }
  return Report(cases.size(), failures);
}
