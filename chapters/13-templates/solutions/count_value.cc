#include "count_value.h"

template <typename T>
int CountValue(const std::vector<T>& values, const T& target) {
  int count{};
  for (const T& value : values) {
    if (value == target) {
      ++count;
    }
  }
  return count;
}

template int CountValue(const std::vector<int>&, const int&);
template int CountValue(const std::vector<std::string>&, const std::string&);
