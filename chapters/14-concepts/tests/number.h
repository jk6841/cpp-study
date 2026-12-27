#ifndef CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_NUMBER_H_
#define CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_NUMBER_H_

// T가 수(integral 또는 floating-point)이면 true.
// bool, char, wchar_t, char8_t는 수로 치지 않는다. unsigned char는 수다.
template <typename T>
bool IsNumber();

#endif  // CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_NUMBER_H_
