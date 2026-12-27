#include "count_char.h"

int CountChar(const std::string& text, char target) {
  int count{};
  for (const char letter : text) {
    if (letter == target) {
      ++count;
    }
  }
  return count;
}
