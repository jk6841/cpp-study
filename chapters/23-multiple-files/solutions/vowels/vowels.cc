#include "vowels.h"

#include <string>

namespace {

bool IsVowel(char c) {
  return std::string{"aeiouAEIOU"}.find(c) != std::string::npos;
}

}  // namespace

int CountVowels(const std::string& text) {
  int count{};
  for (const char c : text) {
    if (IsVowel(c)) {
      ++count;
    }
  }
  return count;
}
