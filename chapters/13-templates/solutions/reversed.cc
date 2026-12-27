#include "reversed.h"

template <typename T>
std::vector<T> Reversed(const std::vector<T>& values) {
  std::vector<T> result;
  for (int i{static_cast<int>(values.size()) - 1}; i >= 0; --i) {
    result.push_back(values[static_cast<std::size_t>(i)]);
  }
  return result;
}

template std::vector<int> Reversed(const std::vector<int>&);
template std::vector<std::string> Reversed(const std::vector<std::string>&);
