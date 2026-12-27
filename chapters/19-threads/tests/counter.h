#ifndef CPP_STUDY_CHAPTERS_19_THREADS_TESTS_COUNTER_H_
#define CPP_STUDY_CHAPTERS_19_THREADS_TESTS_COUNTER_H_

#include <mutex>

// 여러 thread가 함께 써도 안전한 counter.
class Counter {
 public:
  void Add(int amount);
  int Value() const;

 private:
  mutable std::mutex mutex_;
  int value_{};
};

#endif  // CPP_STUDY_CHAPTERS_19_THREADS_TESTS_COUNTER_H_
