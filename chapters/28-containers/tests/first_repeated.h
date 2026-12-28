#ifndef CPP_STUDY_CHAPTERS_28_CONTAINERS_TESTS_FIRST_REPEATED_H_
#define CPP_STUDY_CHAPTERS_28_CONTAINERS_TESTS_FIRST_REPEATED_H_

#include <optional>
#include <vector>

// 앞에서부터 볼 때, 앞에 이미 나온 값이 처음으로 다시 나오면 그 값을 돌려준다.
// 겹치는 값이 없으면 std::nullopt를 돌려준다.
std::optional<int> FirstRepeated(const std::vector<int>& values);

#endif  // CPP_STUDY_CHAPTERS_28_CONTAINERS_TESTS_FIRST_REPEATED_H_
