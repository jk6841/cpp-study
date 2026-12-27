#include "parse_number.h"

std::optional<int> ParseNumber(const std::string& text) {
  if (text.empty() || text.size() > 9) {
    return std::nullopt;
  }
  int result{};
  for (const char letter : text) {
    if (letter < '0' || letter > '9') {
      return std::nullopt;
    }
    result = result * 10 + (letter - '0');
  }
  return result;
}
