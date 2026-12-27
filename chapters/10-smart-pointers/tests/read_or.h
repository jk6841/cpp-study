#ifndef CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_READ_OR_H_
#define CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_READ_OR_H_

#include <memory>

// 값이 살아 있으면 그 값, 사라졌으면 fallback.
int ReadOr(const std::weak_ptr<int>& weak, int fallback);

#endif  // CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_READ_OR_H_
