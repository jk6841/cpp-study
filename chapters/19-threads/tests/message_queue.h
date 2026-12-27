#ifndef CPP_STUDY_CHAPTERS_19_THREADS_TESTS_MESSAGE_QUEUE_H_
#define CPP_STUDY_CHAPTERS_19_THREADS_TESTS_MESSAGE_QUEUE_H_

#include <condition_variable>
#include <mutex>
#include <queue>

// 먼저 넣은 값이 먼저 나온다. 비어 있으면 Pop은 값이 들어올 때까지 기다린다.
class MessageQueue {
 public:
  void Push(int message);
  int Pop();

 private:
  std::mutex mutex_;
  std::condition_variable not_empty_;
  std::queue<int> messages_;
};

#endif  // CPP_STUDY_CHAPTERS_19_THREADS_TESTS_MESSAGE_QUEUE_H_
