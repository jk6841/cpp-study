#ifndef CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_ROW_SUMS_H_
#define CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_ROW_SUMS_H_

#include <vector>

// grid는 가로 cols칸인 표를 한 줄씩 이어 붙인 것이다. 각 줄의 합을 돌려준다.
// cols는 1 이상이고 grid.size()는 cols의 배수다.
std::vector<int> RowSums(const std::vector<int>& grid, int cols);

#endif  // CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_ROW_SUMS_H_
