#ifndef CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_PARALLEL_MAX_H_
#define CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_PARALLEL_MAX_H_

#include <vector>

// 값마다 thread를 만들고 compare_exchange_weak로 가장 큰 값을 구한다.
// values가 비어 있으면 0. values의 값은 음수일 수 있다.
int ParallelMax(const std::vector<int>& values);

#endif  // CPP_STUDY_CHAPTERS_20_SYNCHRONIZATION_TESTS_PARALLEL_MAX_H_
