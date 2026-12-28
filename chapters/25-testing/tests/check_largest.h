#ifndef CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_LARGEST_H_
#define CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_LARGEST_H_

#include <vector>

// LargestFunction: 가장 큰 값을 돌려준다. 비어 있으면 0.
// 원소는 100개 이하, 값은 -1000 이상 1000 이하다.
using LargestFunction = int (*)(const std::vector<int>&);

// largest가 위 설명대로 동작하면 true, 하나라도 다르면 false.
bool CheckLargest(LargestFunction largest);

#endif  // CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_LARGEST_H_
