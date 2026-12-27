#ifndef CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_KIND_H_
#define CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_KIND_H_

#include <string>

// integral이면 "integer", floating-point이면 "floating", 그 밖에는 "other".
template <typename T>
std::string Kind(const T& value);

#endif  // CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_KIND_H_
