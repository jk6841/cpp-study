#include "addable.h"

#include <concepts>
#include <string>
#include <vector>

// TODO: README의 설명대로 완성한다.
template <typename T>
concept Addable = false;

template <typename T>
bool IsAddable() {
  return Addable<T>;
}

// 아래 줄은 고치지 않는다. test가 쓰는 type의 code를 만든다.
template bool IsAddable<int>();
template bool IsAddable<double>();
template bool IsAddable<float>();
template bool IsAddable<long>();
template bool IsAddable<std::string>();
template bool IsAddable<unsigned int>();
template bool IsAddable<long long>();
template bool IsAddable<char>();
template bool IsAddable<bool>();
template bool IsAddable<short>();
template bool IsAddable<int*>();
template bool IsAddable<std::vector<int>>();
template bool IsAddable<Money>();
template bool IsAddable<Name>();
template bool IsAddable<Meter>();
template bool IsAddable<unsigned char>();
template bool IsAddable<signed char>();
template bool IsAddable<char*>();
template bool IsAddable<unsigned long>();
template bool IsAddable<long double>();
