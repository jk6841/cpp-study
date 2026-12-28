#include "hash_set.h"

#include <algorithm>
#include <cstddef>
#include <vector>

bool HashSet::Insert(int key) {
  if (Contains(key)) {
    return false;
  }
  // 음수도 unsigned로 바꾸면 0 이상이 된다.
  buckets_[static_cast<unsigned int>(key) % kBucketCount].push_back(key);
  ++size_;
  return true;
}

bool HashSet::Contains(int key) const {
  const std::vector<int>& bucket{
      buckets_[static_cast<unsigned int>(key) % kBucketCount]};
  return std::find(bucket.begin(), bucket.end(), key) != bucket.end();
}

bool HashSet::Erase(int key) {
  std::vector<int>& bucket{
      buckets_[static_cast<unsigned int>(key) % kBucketCount]};
  const auto found{std::find(bucket.begin(), bucket.end(), key)};
  if (found == bucket.end()) {
    return false;
  }
  bucket.erase(found);
  --size_;
  return true;
}
