#include "bank_account.h"

BankAccount::BankAccount(int initial) : balance_{initial > 0 ? initial : 0} {}

bool BankAccount::Deposit(int amount) {
  if (amount <= 0) {
    return false;
  }
  balance_ += amount;
  return true;
}

bool BankAccount::Withdraw(int amount) {
  if (amount <= 0 || amount > balance_) {
    return false;
  }
  balance_ -= amount;
  return true;
}

int BankAccount::balance() const { return balance_; }
