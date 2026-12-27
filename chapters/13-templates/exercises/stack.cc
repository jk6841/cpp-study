#include "stack.h"

// TODO: README의 설명대로 완성한다.
template <typename T>
void Stack<T>::Push([[maybe_unused]] const T& value) {}

template <typename T>
std::optional<T> Stack<T>::Pop() {
  return std::nullopt;
}

template <typename T>
int Stack<T>::Size() const {
  return 0;
}

// 아래 줄은 고치지 않는다. test가 쓰는 type의 code를 만든다.
template class Stack<int>;
template class Stack<std::string>;
