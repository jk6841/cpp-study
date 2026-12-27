#include "size_of.h"

#include <concepts>
#include <cstddef>
#include <string>
#include <vector>

template <typename T>
concept HasSize = requires(const T& value) {
  { value.size() } -> std::convertible_to<std::size_t>;
};

template <typename T>
int SizeOf(const T& value) {
  if constexpr (HasSize<T>) {
    return static_cast<int>(value.size());
  } else {
    return 1;
  }
}

template int SizeOf(const std::string&);
template int SizeOf(const std::vector<int>&);
template int SizeOf(const int&);
template int SizeOf(const double&);
template int SizeOf(const char&);
template int SizeOf(const bool&);
template int SizeOf(const long&);
