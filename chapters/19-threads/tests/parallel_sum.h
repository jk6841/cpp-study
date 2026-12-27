#ifndef CPP_STUDY_CHAPTERS_19_THREADS_TESTS_PARALLEL_SUM_H_
#define CPP_STUDY_CHAPTERS_19_THREADS_TESTS_PARALLEL_SUM_H_

#include <vector>

// values를 thread_count개의 thread가 나눠 더한다. thread_count는 1 이상이다.
long long ParallelSum(const std::vector<int>& values, int thread_count);

#endif  // CPP_STUDY_CHAPTERS_19_THREADS_TESTS_PARALLEL_SUM_H_
