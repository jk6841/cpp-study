#include "coins.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<Coin> coins;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, 0},
      {{Coin::kTen}, 10},
      {{Coin::kFifty}, 50},
      {{Coin::kHundred}, 100},
      {{Coin::kFiveHundred}, 500},
      {{Coin::kTen, Coin::kTen}, 20},
      {{Coin::kTen, Coin::kFifty}, 60},
      {{Coin::kHundred, Coin::kHundred, Coin::kHundred}, 300},
      {{Coin::kFiveHundred, Coin::kFiveHundred}, 1000},
      {{Coin::kTen, Coin::kFifty, Coin::kHundred, Coin::kFiveHundred}, 660},
      {{Coin::kFiveHundred, Coin::kHundred, Coin::kFifty, Coin::kTen}, 660},
      {{Coin::kFifty, Coin::kFifty, Coin::kFifty, Coin::kFifty}, 200},
      {{Coin::kTen, Coin::kTen, Coin::kTen, Coin::kTen, Coin::kTen, Coin::kTen,
        Coin::kTen, Coin::kTen, Coin::kTen, Coin::kTen},
       100},
      {{Coin::kHundred, Coin::kTen}, 110},
      {{Coin::kFiveHundred, Coin::kTen, Coin::kTen}, 520},
      {{Coin::kFifty, Coin::kFifty, Coin::kHundred}, 200},
      {{Coin::kFiveHundred, Coin::kFiveHundred, Coin::kFiveHundred,
        Coin::kFiveHundred, Coin::kFiveHundred, Coin::kFiveHundred,
        Coin::kFiveHundred},
       3500},
      {{Coin::kTen, Coin::kHundred, Coin::kTen, Coin::kHundred}, 220},
      {{Coin::kHundred, Coin::kHundred, Coin::kHundred, Coin::kHundred,
        Coin::kHundred, Coin::kHundred, Coin::kHundred, Coin::kHundred,
        Coin::kHundred, Coin::kHundred, Coin::kHundred, Coin::kHundred,
        Coin::kHundred, Coin::kHundred, Coin::kHundred, Coin::kHundred,
        Coin::kHundred, Coin::kHundred, Coin::kHundred, Coin::kHundred,
        Coin::kHundred, Coin::kHundred, Coin::kHundred, Coin::kHundred,
        Coin::kHundred},
       2500},
      {{Coin::kFiveHundred, Coin::kFiveHundred, Coin::kFiveHundred,
        Coin::kHundred, Coin::kHundred, Coin::kFifty, Coin::kTen},
       1760}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const int actual{TotalValue(test.coins)};
    if (actual != test.expected) {
      std::cout << std::format("case {} 동전 {}개: 기대 {}, 실제 {}\n", number,
                               test.coins.size(), test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
