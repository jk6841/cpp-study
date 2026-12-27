#include "max_of_three.h"

template <typename T>
T MaxOfThree(const T& a, const T& b, const T& c) {
  T largest{a};
  if (largest < b) {
    largest = b;
  }
  if (largest < c) {
    largest = c;
  }
  return largest;
}

template int MaxOfThree(const int&, const int&, const int&);
template double MaxOfThree(const double&, const double&, const double&);
template std::string MaxOfThree(const std::string&, const std::string&,
                                const std::string&);
