#include "int_vector.h"

#include <cstddef>
#include <memory>
#include <utility>

void IntVector::PushBack(int value) {
  if (size_ == capacity_) {
    const std::size_t next{capacity_ == 0 ? 1 : capacity_ * 2};
    auto bigger{std::make_unique<int[]>(next)};
    for (std::size_t i{}; i < size_; ++i) {
      bigger[i] = data_[i];
    }
    data_ = std::move(bigger);
    capacity_ = next;
  }
  data_[size_] = value;
  ++size_;
}

void IntVector::PopBack() { --size_; }

int IntVector::Get(std::size_t index) const { return data_[index]; }
