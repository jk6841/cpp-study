#include "most_frequent.h"

#include <string>
#include <unordered_map>
#include <vector>

std::string MostFrequent(const std::vector<std::string>& words) {
  std::unordered_map<std::string, int> counts;
  for (const std::string& word : words) {
    ++counts[word];
  }
  std::string best;
  int best_count{};
  for (const auto& [word, count] : counts) {
    if (count > best_count || (count == best_count && word < best)) {
      best = word;
      best_count = count;
    }
  }
  return best;
}
