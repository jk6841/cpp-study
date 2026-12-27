#include "int_array.h"

IntArray::IntArray(int size) : data_{new int[size]{}}, size_{size} {}

IntArray::IntArray(const IntArray& other)
    : data_{new int[other.size_]{}}, size_{other.size_} {
  for (int i{}; i < size_; ++i) {
    data_[i] = other.data_[i];
  }
}

IntArray& IntArray::operator=(const IntArray& other) {
  if (this == &other) {
    return *this;
  }
  delete[] data_;
  size_ = other.size_;
  data_ = new int[size_]{};
  for (int i{}; i < size_; ++i) {
    data_[i] = other.data_[i];
  }
  return *this;
}

IntArray::~IntArray() { delete[] data_; }
