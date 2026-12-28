#include "clock_time.h"

#include <format>
#include <sstream>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  ClockTime time;
  std::string expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{0, 0}, "00:00|"},   {{0, 1}, "00:01|"},   {{0, 9}, "00:09|"},
      {{0, 10}, "00:10|"},  {{0, 59}, "00:59|"},  {{1, 0}, "01:00|"},
      {{1, 1}, "01:01|"},   {{9, 5}, "09:05|"},   {{9, 59}, "09:59|"},
      {{10, 0}, "10:00|"},  {{10, 10}, "10:10|"}, {{11, 30}, "11:30|"},
      {{12, 0}, "12:00|"},  {{12, 34}, "12:34|"}, {{13, 7}, "13:07|"},
      {{19, 8}, "19:08|"},  {{20, 20}, "20:20|"}, {{23, 0}, "23:00|"},
      {{23, 59}, "23:59|"}, {{5, 45}, "05:45|"}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::ostringstream out;
    out << test.time << '|';  // 이어서 출력할 수 있어야 한다.
    if (out.str() != test.expected) {
      std::cout << std::format("case {}: 기대 {}, 실제 {}\n", number,
                               test.expected, out.str());
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
