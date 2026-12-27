#ifndef CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_BANK_ACCOUNT_H_
#define CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_BANK_ACCOUNT_H_

// 잔액은 0보다 작아지지 않는다.
class BankAccount {
 public:
  // initial이 음수면 잔액은 0이다.
  explicit BankAccount(int initial);

  // amount가 0보다 크면 더하고 true. 아니면 그대로 두고 false.
  bool Deposit(int amount);

  // amount가 0보다 크고 잔액 이하면 빼고 true. 아니면 false.
  bool Withdraw(int amount);

  int balance() const;

 private:
  int balance_{};
};

#endif  // CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_BANK_ACCOUNT_H_
