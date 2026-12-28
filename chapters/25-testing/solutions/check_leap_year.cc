#include "check_leap_year.h"

#include <vector>

bool CheckLeapYear(LeapYearFunction is_leap_year) {
  const std::vector<int> leap{4, 8, 400, 800, 1200, 1996, 2000, 2024, 2400};
  const std::vector<int> common{1,    2,    3,    100,  200,  1000,
                                1900, 2001, 2002, 2023, 2100, 2200};
  for (const int year : leap) {
    if (!is_leap_year(year)) {
      return false;
    }
  }
  for (const int year : common) {
    if (is_leap_year(year)) {
      return false;
    }
  }
  return true;
}
