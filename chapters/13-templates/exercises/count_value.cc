#include "count_value.h"

// TODO: README의 설명대로 완성한다.
template <typename T>
int CountValue([[maybe_unused]] const std::vector<T>& values,
               [[maybe_unused]] const T& target) {
  return 0;
}

// 아래 줄은 고치지 않는다. test가 쓰는 type의 code를 만든다.
template int CountValue(const std::vector<int>&, const int&);
template int CountValue(const std::vector<std::string>&, const std::string&);
