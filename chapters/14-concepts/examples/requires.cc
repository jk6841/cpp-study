#include <concepts>
#include <cstddef>
#include <format>
#include <iostream>
#include <string>

namespace {

template <typename T>
concept HasSize = requires(const T& value) {
  { value.size() } -> std::convertible_to<std::size_t>;
};

template <typename T>
void Print([[maybe_unused]] const T& value) {
  if constexpr (HasSize<T>) {
    std::cout << std::format("size {}\n", value.size());
  } else {
    std::cout << "size가 없다\n";
  }
}

}  // namespace

int main() {
  Print(std::string{"hello"});
  Print(3);
}
