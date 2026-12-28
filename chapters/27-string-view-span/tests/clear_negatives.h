#ifndef CPP_STUDY_CHAPTERS_27_STRING_VIEW_SPAN_TESTS_CLEAR_NEGATIVES_H_
#define CPP_STUDY_CHAPTERS_27_STRING_VIEW_SPAN_TESTS_CLEAR_NEGATIVES_H_

#include <span>

// values에서 음수인 element를 모두 0으로 바꾼다.
void ClearNegatives(std::span<int> values);

#endif  // CPP_STUDY_CHAPTERS_27_STRING_VIEW_SPAN_TESTS_CLEAR_NEGATIVES_H_
