#include "reversed.h"

// TODO: README의 설명대로 완성한다.
template <typename T>
std::vector<T> Reversed([[maybe_unused]] const std::vector<T>& values) {
  return {};
}

// 아래 줄은 고치지 않는다. test가 쓰는 type의 code를 만든다.
template std::vector<int> Reversed(const std::vector<int>&);
template std::vector<std::string> Reversed(const std::vector<std::string>&);
