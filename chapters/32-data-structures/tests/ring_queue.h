#ifndef CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_RING_QUEUE_H_
#define CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_RING_QUEUE_H_

#include <cstddef>
#include <optional>
#include <vector>

// 크기가 정해진 array를 돌려 쓰는 queue.
class RingQueue {
 public:
  // capacity는 1 이상이다.
  explicit RingQueue(std::size_t capacity) : data_(capacity) {}

  // 뒤에 넣는다. 꽉 차 있으면 넣지 않고 false.
  bool Push(int value);
  // 앞의 값을 꺼낸다. 비어 있으면 std::nullopt.
  std::optional<int> Pop();

  std::size_t size() const { return size_; }

 private:
  std::vector<int> data_;  // 크기는 바꾸지 않는다.
  std::size_t front_{0};   // 가장 앞 값의 위치
  std::size_t size_{0};
};

#endif  // CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_RING_QUEUE_H_
