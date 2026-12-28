#include "student.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  Student first;
  Student second;
  bool expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{"a", 1}, {"b", 2}, false},        {{"a", 2}, {"b", 1}, true},
      {{"a", 1}, {"b", 1}, true},         {{"b", 1}, {"a", 1}, false},
      {{"a", 1}, {"a", 1}, false},        {{"z", 100}, {"a", 0}, true},
      {{"a", 0}, {"z", 100}, false},      {{"kim", 90}, {"lee", 90}, true},
      {{"lee", 90}, {"kim", 90}, false},  {{"kim", 91}, {"lee", 90}, true},
      {{"kim", 89}, {"lee", 90}, false},  {{"ann", 50}, {"anna", 50}, true},
      {{"anna", 50}, {"ann", 50}, false}, {{"x", -1}, {"y", -2}, true},
      {{"y", -2}, {"x", -1}, false},      {{"Bob", 70}, {"bob", 70}, true},
      {{"bob", 70}, {"Bob", 70}, false},  {{"m", 100}, {"m", 99}, true},
      {{"m", 99}, {"m", 100}, false},     {{"same", 77}, {"same", 77}, false}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const bool actual{test.first < test.second};
    if (actual != test.expected) {
      std::cout << std::format("case {}: {}({}) < {}({}): 기대 {}, 실제 {}\n",
                               number, test.first.name, test.first.score,
                               test.second.name, test.second.score,
                               test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
