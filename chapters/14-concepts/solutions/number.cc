#include "number.h"

#include <concepts>
#include <cstddef>
#include <string>
#include <vector>

template <typename T>
concept Number = (std::integral<T> || std::floating_point<T>) &&
                 !std::same_as<T, bool> && !std::same_as<T, char> &&
                 !std::same_as<T, wchar_t> && !std::same_as<T, char8_t>;

template <typename T>
bool IsNumber() {
  return Number<T>;
}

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
