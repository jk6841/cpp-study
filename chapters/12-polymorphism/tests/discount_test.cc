#include "discount.h"

#include <format>
#include <memory>
#include <vector>

#include "run_cases.h"

namespace {

struct Rule {
  char kind;  // F: FixedDiscount, P: PercentDiscount
  int amount;
};

struct Args {
  int price;
  std::vector<Rule> rules;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {1000, {}, 1000},
      {1000, {{'F', 100}}, 900},
      {1000, {{'P', 10}}, 900},
      {1000, {{'F', 1000}}, 0},
      {1000, {{'F', 2000}}, 0},
      {1000, {{'P', 100}}, 0},
      {1000, {{'P', 0}}, 1000},
      {1000, {{'F', 0}}, 1000},
      {999, {{'P', 10}}, 900},
      {1, {{'P', 50}}, 1},
      {1000, {{'F', 100}, {'P', 10}}, 810},
      {1000, {{'P', 10}, {'F', 100}}, 800},
      {1000, {{'P', 50}, {'P', 50}}, 250},
      {1000, {{'F', 600}, {'F', 600}}, 0},
      {0, {{'F', 1}, {'P', 10}}, 0},
      {5000, {{'P', 20}, {'P', 20}, {'F', 200}}, 3000},
      {100, {{'F', 99}, {'P', 99}}, 1},
      {12345, {{'P', 33}}, 8272},
      {800, {{'F', 300}, {'F', 300}, {'F', 300}}, 0},
      {2000, {{'P', 5}, {'F', 5}, {'P', 5}, {'F', 5}}, 1796}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::vector<std::unique_ptr<PriceRule>> rules;
    for (const Rule& rule : test.rules) {
      if (rule.kind == 'F') {
        rules.push_back(std::make_unique<FixedDiscount>(rule.amount));
      } else {
        rules.push_back(std::make_unique<PercentDiscount>(rule.amount));
      }
    }
    const int actual{ApplyAll(test.price, rules)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: 처음 {}: 기대 {}, 실제 {}\n", number,
                               test.price, test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
