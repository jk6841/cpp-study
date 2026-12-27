#include "days_between.h"

#include <chrono>

namespace {

std::chrono::sys_days ToDays(int year, int month, int day) {
  return std::chrono::year{year} /
         std::chrono::month{static_cast<unsigned int>(month)} /
         std::chrono::day{static_cast<unsigned int>(day)};
}

}  // namespace

int DaysBetween(int from_year, int from_month, int from_day, int to_year,
                int to_month, int to_day) {
  const std::chrono::days difference{ToDays(to_year, to_month, to_day) -
                                     ToDays(from_year, from_month, from_day)};
  return static_cast<int>(difference.count());
}
