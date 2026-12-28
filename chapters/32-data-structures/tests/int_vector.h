#ifndef CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_INT_VECTOR_H_
#define CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_INT_VECTOR_H_

#include <cstddef>
#include <memory>

// std::vector 없이 만드는 int의 동적 array.
class IntVector {
 public:
  // 꽉 차 있으면 capacity를 2배로(0이면 1로) 늘린 뒤 뒤에 넣는다.
  void PushBack(int value);
  // 마지막 값을 없앤다. 비어 있을 때는 부르지 않는다. capacity는 그대로다.
  void PopBack();
  // index는 0 이상 size() 미만이다.
  int Get(std::size_t index) const;

  std::size_t size() const { return size_; }
  std::size_t capacity() const { return capacity_; }

 private:
  std::unique_ptr<int[]> data_;
  std::size_t size_{0};
  std::size_t capacity_{0};
};

#endif  // CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_INT_VECTOR_H_
