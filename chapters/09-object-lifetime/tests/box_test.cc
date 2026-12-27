#include "box.h"

#include <format>
#include <utility>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int first;
  int second;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {1, 2},      {2, 1},     {0, 0},   {0, 5},          {5, 0},
      {-1, 1},     {1, -1},    {7, 7},   {10, 20},        {20, 10},
      {100, -100}, {123, 456}, {-5, -6}, {999, 1},        {1, 999},
      {42, 24},    {8, 0},     {0, 8},   {2147483647, 1}, {1, 2147483647}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    Box source{test.first};
    Box moved{std::move(source)};
    const bool construct_ok{!source.has_value() && moved.has_value() &&
                            moved.value() == test.first};

    Box target{test.second};
    target = std::move(moved);
    const bool assign_ok{!moved.has_value() && target.value() == test.first &&
                         target.has_value()};

    Box& alias{target};
    target = std::move(alias);  // 자기 자신 이동
    const bool self_ok{target.has_value() && target.value() == test.first};

    target = std::move(source);  // 빈 Box를 이동
    const bool empty_ok{!target.has_value()};

    if (!construct_ok || !assign_ok || !self_ok || !empty_ok) {
      std::cout << std::format(
          "case {}: Box({}): 이동 생성 {}, 이동 대입 {}, 자기 이동 {}, 빈 값 "
          "{}\n",
          number, test.first, construct_ok, assign_ok, self_ok, empty_ok);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
