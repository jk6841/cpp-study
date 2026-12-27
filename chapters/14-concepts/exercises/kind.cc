#include "kind.h"

#include <concepts>
#include <vector>

// TODO: README의 설명대로 완성한다.
template <typename T>
std::string Kind([[maybe_unused]] const T& value) {
  return "";
}

// 아래 줄은 고치지 않는다. test가 쓰는 type의 code를 만든다.
template std::string Kind(const int&);
template std::string Kind(const long&);
template std::string Kind(const char&);
template std::string Kind(const bool&);
template std::string Kind(const unsigned int&);
template std::string Kind(const long long&);
template std::string Kind(const double&);
template std::string Kind(const float&);
template std::string Kind(const long double&);
template std::string Kind(const std::string&);
template std::string Kind(const std::vector<int>&);
