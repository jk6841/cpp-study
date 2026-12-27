#include "message_queue.h"

#include <mutex>

void MessageQueue::Push(int message) {
  {
    const std::lock_guard<std::mutex> lock{mutex_};
    messages_.push(message);
  }
  not_empty_.notify_one();
}

int MessageQueue::Pop() {
  std::unique_lock<std::mutex> lock{mutex_};
  not_empty_.wait(lock, [this] { return !messages_.empty(); });
  const int message{messages_.front()};
  messages_.pop();
  return message;
}
