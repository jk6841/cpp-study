#ifndef CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_PAIR_SUM_H_
#define CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_PAIR_SUM_H_

#include <vector>

// 서로 다른 두 위치의 값을 더해 target이 되면 true.
// 값이 200000개여도 1초 안에 끝나야 한다.
bool HasPairWithSum(const std::vector<int>& values, int target);

#endif  // CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_PAIR_SUM_H_
