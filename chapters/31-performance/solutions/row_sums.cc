#include "row_sums.h"

#include <cstddef>
#include <vector>

std::vector<int> RowSums(const std::vector<int>& grid, int cols) {
  const std::size_t width{static_cast<std::size_t>(cols)};
  std::vector<int> sums(grid.size() / width);
  for (std::size_t i{}; i < grid.size(); ++i) {
    sums[i / width] += grid[i];
  }
  return sums;
}
