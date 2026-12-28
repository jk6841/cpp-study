#ifndef CPP_STUDY_CHAPTERS_28_CONTAINERS_TESTS_TOP_K_H_
#define CPP_STUDY_CHAPTERS_28_CONTAINERS_TESTS_TOP_K_H_

#include <vector>

// values에서 큰 값 k개를 큰 것부터 돌려준다. k는 0 이상이다.
// values의 크기가 k보다 작으면 모든 값을 큰 것부터 돌려준다.
std::vector<int> TopK(const std::vector<int>& values, int k);

#endif  // CPP_STUDY_CHAPTERS_28_CONTAINERS_TESTS_TOP_K_H_
