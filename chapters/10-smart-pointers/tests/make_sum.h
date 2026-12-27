#ifndef CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_MAKE_SUM_H_
#define CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_MAKE_SUM_H_

#include <memory>
#include <vector>

// 합을 담은 unique_ptr. numbers가 비어 있으면 nullptr.
std::unique_ptr<int> MakeSum(const std::vector<int>& numbers);

#endif  // CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_MAKE_SUM_H_
