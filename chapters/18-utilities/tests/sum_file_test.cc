#include "sum_file.h"

#include <cstdio>
#include <format>
#include <fstream>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  bool exists;
  std::string content;
  int expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{true, "", 0},
                                {true, "0", 0},
                                {true, "5", 5},
                                {true, "1 2", 3},
                                {true, "1\n2\n3\n", 6},
                                {true, "  7  ", 7},
                                {true, "-4", -4},
                                {true, "10 -10", 0},
                                {true, "100 200 300", 600},
                                {true, "1\n\n\n2", 3},
                                {true, "1\t2", 3},
                                {true, "3 3 3 3", 12},
                                {true, "999 1", 1000},
                                {true, "-1 -2 -3", -6},
                                {true, "2\n", 2},
                                {true, "1 2 3 4 5 6 7 8 9 10", 55},
                                {true, "50 -20", 30},
                                {true, "123456", 123456},
                                {false, "", -1},
                                {false, "", -1}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::string path{std::format("sum_file_case_{}.txt", number)};
    std::remove(path.c_str());
    if (test.exists) {
      std::ofstream{path} << test.content;
    }
    const int actual{SumFile(path)};
    std::remove(path.c_str());
    if (actual != test.expected) {
      std::cout << std::format("case {}: 기대 {}, 실제 {}\n", number,
                               test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
