#include <coroutine>
#include <exception>
#include <iostream>

namespace {

struct Task {
  struct promise_type {  // 표준이 정한 이름
    Task get_return_object() {
      return Task{std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() { std::terminate(); }
  };

  std::coroutine_handle<promise_type> handle;
};

Task Steps() {
  std::cout << "첫 번째\n";
  co_await std::suspend_always{};  // 부른 쪽으로 돌아간다.
  std::cout << "두 번째\n";
}

}  // namespace

int main() {
  const Task task{Steps()};
  std::cout << "main\n";
  task.handle.resume();
  task.handle.destroy();
}
