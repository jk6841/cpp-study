#include "describe.h"

std::string Describe(const std::variant<int, std::string>& value) {
  if (const int* number{std::get_if<int>(&value)}; number != nullptr) {
    return "integer: " + std::to_string(*number);
  }
  return "string: " + std::get<std::string>(value);
}
