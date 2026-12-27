#include "parallel_squares.h"

#include <cstddef>
#include <thread>
#include <vector>

std::vector<int> ParallelSquares(const std::vector<int>& values) {
  std::vector<int> result(values.size());
  {
    std::vector<std::jthread> threads;
    for (std::size_t i{}; i < values.size(); ++i) {
      // thread마다 다른 원소를 쓰므로 mutex가 필요 없다.
      threads.emplace_back(
          [&values, &result, i] { result[i] = values[i] * values[i]; });
    }
  }
  return result;
}
