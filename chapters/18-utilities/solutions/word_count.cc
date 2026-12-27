#include "word_count.h"

#include <map>
#include <string>
#include <vector>

std::map<std::string, int> WordCount(const std::vector<std::string>& words) {
  std::map<std::string, int> counts;
  for (const std::string& word : words) {
    ++counts[word];  // 없는 key는 0에서 시작한다.
  }
  return counts;
}
