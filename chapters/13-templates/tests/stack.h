#ifndef CPP_STUDY_CHAPTERS_13_TEMPLATES_TESTS_STACK_H_
#define CPP_STUDY_CHAPTERS_13_TEMPLATES_TESTS_STACK_H_

#include <optional>
#include <string>
#include <vector>

// 나중에 넣은 값이 먼저 나온다.
template <typename T>
class Stack {
 public:
  void Push(const T& value);
  // 맨 위의 값을 빼서 돌려준다. 비어 있으면 std::nullopt.
  std::optional<T> Pop();
  int Size() const;

 private:
  std::vector<T> values_;
};

#endif  // CPP_STUDY_CHAPTERS_13_TEMPLATES_TESTS_STACK_H_
