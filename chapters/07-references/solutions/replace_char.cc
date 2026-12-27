#include "replace_char.h"

int ReplaceChar(std::string& text, char from, char to) {
  int count{};
  for (char& letter : text) {
    if (letter == from) {
      letter = to;
      ++count;
    }
  }
  return count;
}
