#ifndef CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_SQUARES_H_
#define CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_SQUARES_H_

#include <vector>

// 0, 1, 4, 9, ... 처음 n개의 제곱수를 돌려준다. n은 0 이상 1000 이하다.
// memory를 한 번만 잡아서 capacity()가 n이 되게 한다.
std::vector<int> Squares(int n);

#endif  // CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_SQUARES_H_
