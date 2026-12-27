#include "latch_sum.h"

#include <cstddef>
#include <latch>
#include <thread>
#include <vector>

int SumOfSquares(const std::vector<int>& values) {
  std::vector<int> squares(values.size());
  std::latch done{static_cast<std::ptrdiff_t>(values.size())};
  std::vector<std::jthread> threads;
  for (std::size_t i{}; i < values.size(); ++i) {
    threads.emplace_back([&values, &squares, &done, i] {
      squares[i] = values[i] * values[i];
      done.count_down();
    });
  }
  done.wait();  // count가 0이 될 때까지 기다린다.
  int sum{};
  for (const int square : squares) {
    sum += square;
  }
  return sum;
}
