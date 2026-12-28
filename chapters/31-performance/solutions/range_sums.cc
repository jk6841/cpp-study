#include "range_sums.h"

#include <cstddef>
#include <cstdint>
#include <vector>

std::vector<std::int64_t> RangeSums(const std::vector<int>& values,
                                    const std::vector<Range>& queries) {
  // prefix[i]는 앞에서 i개의 합이다.
  std::vector<std::int64_t> prefix{0};
  prefix.reserve(values.size() + 1);
  for (const int value : values) {
    prefix.push_back(prefix.back() + value);
  }
  std::vector<std::int64_t> sums;
  sums.reserve(queries.size());
  for (const Range& query : queries) {
    sums.push_back(prefix[static_cast<std::size_t>(query.last)] -
                   prefix[static_cast<std::size_t>(query.first)]);
  }
  return sums;
}
