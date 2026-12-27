#include "addable.h"

#include <concepts>
#include <string>
#include <vector>

template <typename T>
concept Addable = requires(T a, T b) {
  { a + b } -> std::same_as<T>;
};

template <typename T>
bool IsAddable() {
  return Addable<T>;
}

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
