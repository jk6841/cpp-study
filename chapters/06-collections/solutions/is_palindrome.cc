#include "is_palindrome.h"

#include <cstddef>

bool IsPalindrome(const std::string& text) {
  for (std::size_t i{0}; i < text.size() / 2; ++i) {
    if (text[i] != text[text.size() - 1 - i]) {
      return false;
    }
  }
  return true;
}
