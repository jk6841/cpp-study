#include "kind.h"

#include <concepts>
#include <vector>

template <typename T>
std::string Kind([[maybe_unused]] const T& value) {
  if constexpr (std::integral<T>) {
    return "integer";
  } else if constexpr (std::floating_point<T>) {
    return "floating";
  } else {
    return "other";
  }
}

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
