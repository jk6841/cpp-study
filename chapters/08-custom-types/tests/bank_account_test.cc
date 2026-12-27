#include "bank_account.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Operation {
  bool is_deposit;
  int amount;
};

struct Args {
  int initial;
  std::vector<Operation> operations;
  int balance;
  int successes;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {0, {}, 0, 0},
      {100, {}, 100, 0},
      {-50, {}, 0, 0},
      {0, {{true, 10}}, 10, 1},
      {0, {{true, 0}}, 0, 0},
      {0, {{true, -5}}, 0, 0},
      {100, {{false, 30}}, 70, 1},
      {100, {{false, 100}}, 0, 1},
      {100, {{false, 101}}, 100, 0},
      {100, {{false, 0}}, 100, 0},
      {100, {{false, -10}}, 100, 0},
      {0, {{false, 1}}, 0, 0},
      {-10, {{true, 5}}, 5, 1},
      {-10, {{false, 5}}, 0, 0},
      {50, {{true, 50}, {false, 100}}, 0, 2},
      {50, {{false, 60}, {true, 10}, {false, 60}}, 0, 2},
      {10, {{false, 5}, {false, 5}, {false, 5}}, 0, 2},
      {1, {{true, 1}, {true, 1}, {false, 3}}, 0, 3},
      {500, {{true, -1}, {false, -1}, {true, 0}, {false, 0}}, 500, 0},
      {1000, {{false, 999}, {false, 2}, {false, 1}, {true, 7}}, 7, 3}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    BankAccount account{test.initial};
    int successes{};
    for (const Operation& operation : test.operations) {
      const bool ok{operation.is_deposit ? account.Deposit(operation.amount)
                                         : account.Withdraw(operation.amount)};
      if (ok) {
        ++successes;
      }
    }
    if (account.balance() != test.balance || successes != test.successes) {
      std::cout << std::format(
          "case {}: 처음 {}: 기대 잔액 {} 성공 {}번, 실제 잔액 {} 성공 {}번\n",
          number, test.initial, test.balance, test.successes, account.balance(),
          successes);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
