#ifndef CPP_STUDY_CHAPTERS_19_THREADS_TESTS_PARALLEL_SQUARES_H_
#define CPP_STUDY_CHAPTERS_19_THREADS_TESTS_PARALLEL_SQUARES_H_

#include <vector>

// 값마다 thread를 하나씩 만들어 제곱을 구한다. 순서는 values와 같다.
std::vector<int> ParallelSquares(const std::vector<int>& values);

#endif  // CPP_STUDY_CHAPTERS_19_THREADS_TESTS_PARALLEL_SQUARES_H_
