#include "stack.h"

template <typename T>
void Stack<T>::Push(const T& value) {
  values_.push_back(value);
}

template <typename T>
std::optional<T> Stack<T>::Pop() {
  if (values_.empty()) {
    return std::nullopt;
  }
  const T top{values_.back()};
  values_.pop_back();
  return top;
}

template <typename T>
int Stack<T>::Size() const {
  return static_cast<int>(values_.size());
}

template class Stack<int>;
template class Stack<std::string>;
