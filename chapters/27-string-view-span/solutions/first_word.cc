#include "first_word.h"

#include <cstddef>
#include <string_view>

std::string_view FirstWord(std::string_view text) {
  const std::size_t begin{text.find_first_not_of(' ')};
  if (begin == std::string_view::npos) {
    return {};
  }
  const std::size_t end{text.find(' ', begin)};
  if (end == std::string_view::npos) {
    return text.substr(begin);
  }
  return text.substr(begin, end - begin);
}
