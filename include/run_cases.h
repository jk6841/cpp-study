#ifndef CPP_STUDY_INCLUDE_RUN_CASES_H_
#define CPP_STUDY_INCLUDE_RUN_CASES_H_

#include <cstddef>
#include <format>
#include <iostream>
#include <string_view>

template <typename Input, typename Output>
struct Case {
  Input input;
  Output expected;
};

// 모든 case로 function을 검사하고, 틀린 case를 모두 출력한다.
// 반환값은 main의 반환값으로 쓴다.
template <typename Input, typename Output, std::size_t kSize>
int RunCases(std::string_view name, const Case<Input, Output> (&cases)[kSize],
             Output (*function)(Input)) {
  int failures{};
  for (const Case<Input, Output>& test : cases) {
    const Output actual{function(test.input)};
    if (actual != test.expected) {
      std::cout << std::format("{}({}): 기대한 값 {}, 실제 값 {}\n", name,
                               test.input, test.expected, actual);
      ++failures;
    }
  }
  std::cout << std::format("{}개 중 {}개 실패\n", kSize, failures);
  return failures == 0 ? 0 : 1;
}

#endif  // CPP_STUDY_INCLUDE_RUN_CASES_H_
