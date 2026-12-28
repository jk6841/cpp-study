#include "money.h"

#include <compare>

Money Money::operator+(const Money& other) const {
  return Money{won_ + other.won_};
}

Money& Money::operator+=(const Money& other) {
  won_ += other.won_;
  return *this;
}

bool Money::operator==(const Money& other) const { return won_ == other.won_; }

std::strong_ordering Money::operator<=>(const Money& other) const {
  return won_ <=> other.won_;
}
