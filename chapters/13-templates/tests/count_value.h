#ifndef CPP_STUDY_CHAPTERS_13_TEMPLATES_TESTS_COUNT_VALUE_H_
#define CPP_STUDY_CHAPTERS_13_TEMPLATES_TESTS_COUNT_VALUE_H_

#include <string>
#include <vector>

// values 안에서 target과 같은 값의 개수.
template <typename T>
int CountValue(const std::vector<T>& values, const T& target);

#endif  // CPP_STUDY_CHAPTERS_13_TEMPLATES_TESTS_COUNT_VALUE_H_
