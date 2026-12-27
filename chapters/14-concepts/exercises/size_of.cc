#include "size_of.h"

#include <concepts>
#include <cstddef>
#include <string>
#include <vector>

// TODO: README의 설명대로 완성한다.
template <typename T>
int SizeOf([[maybe_unused]] const T& value) {
  return 0;
}

// 아래 줄은 고치지 않는다. test가 쓰는 type의 code를 만든다.
template int SizeOf(const std::string&);
template int SizeOf(const std::vector<int>&);
template int SizeOf(const int&);
template int SizeOf(const double&);
template int SizeOf(const char&);
template int SizeOf(const bool&);
template int SizeOf(const long&);
