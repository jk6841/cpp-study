#include "divide.h"

#include <climits>
#include <format>
#include <stdexcept>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int a;
  int b;
  std::string expected;  // 몫 또는 exception 이름
};

std::string Run(int a, int b) {
  try {
    return std::to_string(Divide(a, b));
  } catch (const std::invalid_argument&) {
    return "invalid_argument";
  } catch (const std::overflow_error&) {
    return "overflow_error";
  }
}

}  // namespace

int main() {
  const std::vector<Args> cases{{10, 2, "5"},
                                {10, 3, "3"},
                                {-10, 3, "-3"},
                                {10, -3, "-3"},
                                {0, 5, "0"},
                                {5, 1, "5"},
                                {5, -1, "-5"},
                                {1, 2, "0"},
                                {100, 10, "10"},
                                {INT_MAX, 1, "2147483647"},
                                {INT_MAX, -1, "-2147483647"},
                                {INT_MIN, 1, "-2147483648"},
                                {INT_MIN, 2, "-1073741824"},
                                {INT_MIN, -1, "overflow_error"},
                                {1, 0, "invalid_argument"},
                                {0, 0, "invalid_argument"},
                                {-5, 0, "invalid_argument"},
                                {INT_MAX, 0, "invalid_argument"},
                                {INT_MIN, 0, "invalid_argument"},
                                {7, 7, "1"}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::string actual{Run(test.a, test.b)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: Divide({}, {}): 기대 {}, 실제 {}\n",
                               number, test.a, test.b, test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
