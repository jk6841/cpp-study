#ifndef CPP_STUDY_CHAPTERS_28_CONTAINERS_TESTS_MOST_FREQUENT_H_
#define CPP_STUDY_CHAPTERS_28_CONTAINERS_TESTS_MOST_FREQUENT_H_

#include <string>
#include <vector>

// words에 가장 많이 나온 string을 돌려준다.
// 횟수가 같으면 사전 순서로 앞선 것을 돌려준다. words가 비어 있으면 "".
std::string MostFrequent(const std::vector<std::string>& words);

#endif  // CPP_STUDY_CHAPTERS_28_CONTAINERS_TESTS_MOST_FREQUENT_H_
