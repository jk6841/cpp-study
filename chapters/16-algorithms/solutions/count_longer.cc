#include "count_longer.h"

#include <algorithm>
#include <string>
#include <vector>

int CountLonger(const std::vector<std::string>& words, int length) {
  return static_cast<int>(
      std::count_if(words.begin(), words.end(), [length](const std::string& w) {
        return static_cast<int>(w.size()) > length;
      }));
}
