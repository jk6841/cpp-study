#ifndef CPP_STUDY_CHAPTERS_13_TEMPLATES_TESTS_REVERSED_H_
#define CPP_STUDY_CHAPTERS_13_TEMPLATES_TESTS_REVERSED_H_

#include <string>
#include <vector>

// values를 거꾸로 담은 새 vector. 원본은 바꾸지 않는다.
template <typename T>
std::vector<T> Reversed(const std::vector<T>& values);

#endif  // CPP_STUDY_CHAPTERS_13_TEMPLATES_TESTS_REVERSED_H_
