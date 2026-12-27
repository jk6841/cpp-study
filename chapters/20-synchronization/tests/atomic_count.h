#ifndef CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_ATOMIC_COUNT_H_
#define CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_ATOMIC_COUNT_H_

#include <vector>

// thread_count개의 thread로 values 안의 짝수를 센다. atomic을 쓴다.
int CountEven(const std::vector<int>& values, int thread_count);

#endif  // CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_ATOMIC_COUNT_H_
