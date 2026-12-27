#ifndef CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_PARSE_NUMBER_H_
#define CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_PARSE_NUMBER_H_

#include <optional>
#include <string>

// 숫자 1~9개로 된 text를 int로 바꾼다. 그 밖에는 std::nullopt.
std::optional<int> ParseNumber(const std::string& text);

#endif  // CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_PARSE_NUMBER_H_
