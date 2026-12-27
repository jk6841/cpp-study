#include "number.h"

#include <concepts>
#include <cstddef>
#include <string>
#include <vector>

// TODO: README의 설명대로 완성한다.
template <typename T>
concept Number = false;

template <typename T>
bool IsNumber() {
  return Number<T>;
}

// 아래 줄은 고치지 않는다. test가 쓰는 type의 code를 만든다.
template bool IsNumber<int>();
template bool IsNumber<long>();
template bool IsNumber<long long>();
template bool IsNumber<short>();
template bool IsNumber<unsigned int>();
template bool IsNumber<float>();
template bool IsNumber<double>();
template bool IsNumber<long double>();
template bool IsNumber<std::size_t>();
template bool IsNumber<unsigned char>();
template bool IsNumber<bool>();
template bool IsNumber<char>();
template bool IsNumber<std::string>();
template bool IsNumber<int*>();
template bool IsNumber<std::vector<int>>();
template bool IsNumber<wchar_t>();
template bool IsNumber<char8_t>();
template bool IsNumber<double*>();
template bool IsNumber<std::nullptr_t>();
template bool IsNumber<unsigned short>();
