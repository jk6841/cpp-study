#ifndef CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_DESCRIBE_H_
#define CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_DESCRIBE_H_

#include <string>
#include <variant>

// int면 "integer: 5", string이면 "string: abc" 모양으로 돌려준다.
std::string Describe(const std::variant<int, std::string>& value);

#endif  // CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_DESCRIBE_H_
