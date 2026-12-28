#include "top_k.h"

#include <queue>
#include <vector>

std::vector<int> TopK(const std::vector<int>& values, int k) {
  std::priority_queue<int> queue(values.begin(), values.end());
  std::vector<int> result;
  while (!queue.empty() && static_cast<int>(result.size()) < k) {
    result.push_back(queue.top());
    queue.pop();
  }
  return result;
}
