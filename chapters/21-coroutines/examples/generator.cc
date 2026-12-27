#include <coroutine>
#include <exception>
#include <format>
#include <iostream>

namespace {

struct Counter {
  struct promise_type {  // 표준이 정한 이름
    int current{};
    Counter get_return_object() {
      return Counter{std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    std::suspend_always yield_value(int value) {
      current = value;
      return {};
    }
    void return_void() {}
    void unhandled_exception() { std::terminate(); }
  };

  std::coroutine_handle<promise_type> handle;
};

Counter CountToThree() {
  for (int i{1}; i <= 3; ++i) {
    co_yield i;  // 값을 내고 여기서 멈춘다.
  }
}

}  // namespace

int main() {
  const Counter counter{CountToThree()};
  while (true) {
    counter.handle.resume();  // 멈춘 곳부터 다시 실행한다.
    if (counter.handle.done()) {
      break;
    }
    std::cout << std::format("{}\n", counter.handle.promise().current);
  }
  counter.handle.destroy();
}
