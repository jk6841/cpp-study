#ifndef CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_RANGE_SUMS_H_
#define CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_RANGE_SUMS_H_

#include <cstdint>
#include <vector>

// first번째부터 last번째 바로 앞까지. 0 <= first <= last <= values.size()
struct Range {
  int first;
  int last;
};

// query마다 구간의 합을 돌려준다.
// 값과 query가 200000개씩이어도 1초 안에 끝나야 한다.
std::vector<std::int64_t> RangeSums(const std::vector<int>& values,
                                    const std::vector<Range>& queries);

#endif  // CPP_STUDY_CHAPTERS_31_PERFORMANCE_TESTS_RANGE_SUMS_H_
