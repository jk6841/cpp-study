#ifndef CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_MONEY_H_
#define CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_MONEY_H_

#include <compare>

class Money {
 public:
  explicit Money(int won) : won_{won} {}
  int won() const { return won_; }

  Money operator+(const Money& other) const;
  Money& operator+=(const Money& other);
  bool operator==(const Money& other) const;
  std::strong_ordering operator<=>(const Money& other) const;

 private:
  int won_;
};

#endif  // CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_MONEY_H_
