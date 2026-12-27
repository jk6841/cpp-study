#ifndef CPP_STUDY_CHAPTERS_21_COROUTINES_TESTS_GENERATOR_H_
#define CPP_STUDY_CHAPTERS_21_COROUTINES_TESTS_GENERATOR_H_

#include <coroutine>
#include <exception>
#include <utility>

// co_yield로 값을 하나씩 내는 coroutine의 return type. 고치지 않는다.
template <typename T>
class Generator {
 public:
  // 표준이 정한 이름이라 style guide의 이름 규칙을 따르지 않는다.
  struct promise_type {
    T current{};

    Generator get_return_object() {
      return Generator{
          std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    std::suspend_always yield_value(T value) {
      current = std::move(value);
      return {};
    }
    void return_void() {}
    void unhandled_exception() { std::terminate(); }
  };

  explicit Generator(std::coroutine_handle<promise_type> handle)
      : handle_{handle} {}
  Generator(Generator&& other) noexcept
      : handle_{std::exchange(other.handle_, nullptr)} {}
  Generator(const Generator&) = delete;
  Generator& operator=(const Generator&) = delete;
  Generator& operator=(Generator&&) = delete;
  ~Generator() {
    if (handle_) {
      handle_.destroy();
    }
  }

  // 다음 co_yield까지 실행한다. 더 낼 값이 없으면 false.
  bool Next() {
    if (!handle_ || handle_.done()) {
      return false;
    }
    handle_.resume();
    return !handle_.done();
  }
  const T& Value() const { return handle_.promise().current; }

 private:
  std::coroutine_handle<promise_type> handle_;
};

#endif  // CPP_STUDY_CHAPTERS_21_COROUTINES_TESTS_GENERATOR_H_
