#ifndef CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_FIND_INDEX_H_
#define CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_FIND_INDEX_H_

#include <optional>
#include <vector>

// target이 처음 나오는 index. 없으면 std::nullopt.
std::optional<int> FindIndex(const std::vector<int>& numbers, int target);

#endif  // CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_FIND_INDEX_H_
