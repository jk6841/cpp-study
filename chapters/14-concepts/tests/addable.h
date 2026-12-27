#ifndef CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_ADDABLE_H_
#define CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_ADDABLE_H_

// + 가 있는 type.
struct Money {
  int won;
};
inline Money operator+(Money a, Money b) { return Money{a.won + b.won}; }

// +의 결과가 자기 type이 아닌 type.
struct Meter {
  int value;
};
inline int operator+(Meter a, Meter b) { return a.value + b.value; }

// +가 없는 type.
struct Name {};

// T 두 값을 더할 수 있고 결과의 type도 T이면 true.
template <typename T>
bool IsAddable();

#endif  // CPP_STUDY_CHAPTERS_14_CONCEPTS_TESTS_ADDABLE_H_
