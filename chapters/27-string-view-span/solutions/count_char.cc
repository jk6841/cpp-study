#include "count_char.h"

#include <string_view>

int CountChar(std::string_view text, char target) {
  int count{};
  for (const char letter : text) {
    if (letter == target) {
      ++count;
    }
  }
  return count;
}
