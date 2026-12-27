#ifndef CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_COUNTER_H_
#define CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_COUNTER_H_

// 0부터 세는 counter. 0보다 작아지지 않는다.
class Counter {
 public:
  void Increment();
  void Decrement();
  void Reset();
  int value() const;

 private:
  int value_{};
};

#endif  // CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_COUNTER_H_
