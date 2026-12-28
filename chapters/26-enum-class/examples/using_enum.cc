#include <iostream>

enum class Day { kMon, kTue, kWed, kThu, kFri, kSat, kSun };

bool IsWeekend(Day day) {
  using enum Day;  // C++20: 이 function 안에서는 Day::를 생략한다.
  return day == kSat || day == kSun;
}

int main() {
  std::cout << std::boolalpha;
  std::cout << IsWeekend(Day::kFri) << '\n';
  std::cout << IsWeekend(Day::kSun) << '\n';
}
