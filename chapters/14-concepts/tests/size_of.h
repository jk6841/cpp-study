#ifndef CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_SIZE_OF_H_
#define CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_SIZE_OF_H_

// value에 size()가 있으면 그 값, 없으면 1.
template <typename T>
int SizeOf(const T& value);

#endif  // CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_SIZE_OF_H_
