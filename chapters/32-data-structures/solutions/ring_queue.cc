#include "ring_queue.h"

#include <optional>

bool RingQueue::Push(int value) {
  if (size_ == data_.size()) {
    return false;
  }
  data_[(front_ + size_) % data_.size()] = value;
  ++size_;
  return true;
}

std::optional<int> RingQueue::Pop() {
  if (size_ == 0) {
    return std::nullopt;
  }
  const int value{data_[front_]};
  front_ = (front_ + 1) % data_.size();
  --size_;
  return value;
}
