#include "reversed.h"

#include <cstddef>
#include <vector>

// TODO: test가 실패하는 이유를 찾아 고친다.
std::vector<int> Reversed(const std::vector<int>& values) {
  std::vector<int> result;
  for (std::size_t i{}; i <= values.size(); ++i) {
    result.push_back(values[values.size() - i]);
  }
  return result;
}
