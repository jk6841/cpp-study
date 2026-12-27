#include "box.h"

#include <utility>

Box::Box(int value) : data_{new int{value}} {}

Box::Box(Box&& other) noexcept : data_{std::exchange(other.data_, nullptr)} {}

Box& Box::operator=(Box&& other) noexcept {
  if (this != &other) {
    delete data_;
    data_ = std::exchange(other.data_, nullptr);
  }
  return *this;
}

Box::~Box() { delete data_; }
