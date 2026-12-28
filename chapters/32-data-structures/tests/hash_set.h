#ifndef CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_HASH_SET_H_
#define CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_HASH_SET_H_

#include <cstddef>
#include <vector>

// std::unordered_set 없이 만드는 int의 hash set.
class HashSet {
 public:
  // 새로 넣었으면 true, 이미 있으면 false.
  bool Insert(int key);
  bool Contains(int key) const;
  // 없앴으면 true, 없었으면 false.
  bool Erase(int key);

  std::size_t size() const { return size_; }

 private:
  static constexpr std::size_t kBucketCount{8};

  // 같은 bucket에 온 key는 한 vector에 모은다. 음수 key도 0~7번에 넣어야 한다.
  std::vector<std::vector<int>> buckets_ =
      std::vector<std::vector<int>>(kBucketCount);
  std::size_t size_{0};
};

#endif  // CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_HASH_SET_H_
