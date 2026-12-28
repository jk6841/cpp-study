#ifndef CPP_STUDY_CHAPTERS_27_STRING_VIEW_SPAN_TESTS_SUM_SPAN_H_
#define CPP_STUDY_CHAPTERS_27_STRING_VIEW_SPAN_TESTS_SUM_SPAN_H_

#include <span>

// values의 합을 돌려준다. 합은 int 범위를 벗어나지 않는다.
int Sum(std::span<const int> values);

#endif  // CPP_STUDY_CHAPTERS_27_STRING_VIEW_SPAN_TESTS_SUM_SPAN_H_
