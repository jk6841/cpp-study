#ifndef CPP_STUDY_INCLUDE_RUN_CASES_H_
#define CPP_STUDY_INCLUDE_RUN_CASES_H_

#include <cstddef>
#include <format>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

template <typename Input, typename Output>
struct Case {
  Input input;
  Output expected;
};

// std::format은 C++20에서 vector를 출력하지 못해 string으로 바꾼다.
inline std::string ToString(const std::vector<int>& values) {
  std::string text{"{"};
  for (const int value : values) {
    if (text.size() > 1) {
      text += ", ";
    }
    text += std::to_string(value);
  }
  return text + "}";
}

// 값이 다르면 호출한 모양과 함께 출력하고 false를 돌려준다.
template <typename Output>
bool ExpectEqual(std::string_view call, const Output& actual,
                 const Output& expected) {
  if (actual == expected) {
    return true;
  }
  std::cout << std::format("{}: 기대한 값 {}, 실제 값 {}\n", call, expected,
                           actual);
  return false;
}

// 결과를 요약하고 main의 반환값을 돌려준다.
inline int Report(std::size_t total, int failures) {
  std::cout << std::format("{}개 중 {}개 실패\n", total, failures);
  return failures == 0 ? 0 : 1;
}

// 모든 case로 function을 검사하고, 틀린 case를 모두 출력한다.
// 반환값은 main의 반환값으로 쓴다.
template <typename Input, typename Output, std::size_t kSize>
int RunCases(std::string_view name, const Case<Input, Output> (&cases)[kSize],
             Output (*function)(Input)) {
  int failures{};
  for (const Case<Input, Output>& test : cases) {
    if (!ExpectEqual(std::format("{}({})", name, test.input),
                     function(test.input), test.expected)) {
      ++failures;
    }
  }
  return Report(kSize, failures);
}

#endif  // CPP_STUDY_INCLUDE_RUN_CASES_H_
