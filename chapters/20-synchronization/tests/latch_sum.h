#ifndef CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_LATCH_SUM_H_
#define CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_LATCH_SUM_H_

#include <vector>

// worker thread마다 값 하나를 제곱하고, std::latch로 모두 끝나기를 기다린 뒤
// 합을 구한다.
int SumOfSquares(const std::vector<int>& values);

#endif  // CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_LATCH_SUM_H_
