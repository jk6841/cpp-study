#include "money.h"

#include <compare>

// TODO: README의 설명대로 완성한다.
Money Money::operator+([[maybe_unused]] const Money& other) const {
  return Money{0};
}

Money& Money::operator+=([[maybe_unused]] const Money& other) { return *this; }

bool Money::operator==([[maybe_unused]] const Money& other) const {
  return false;
}

std::strong_ordering Money::operator<=>(
    [[maybe_unused]] const Money& other) const {
  return std::strong_ordering::equal;
}
