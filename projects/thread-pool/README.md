# 스레드 풀 (22장 뒤)

thread를 일마다 새로 만들지 않고, 미리 만든 몇 개의 thread가 queue에서 일을 꺼내 처리한다.

```cpp
std::atomic<int> sum{0};
{
  ThreadPool pool{4};
  for (int i{1}; i <= 1000; ++i) {
    pool.Submit([&sum, i] { sum += i; });
  }
}  // 넣은 일이 모두 끝난 뒤 지나간다.
std::cout << sum.load() << '\n';  // 500500
```

## 설계

일은 `std::function<void()>`에 담는다. 인자 없이 부를 수 있는 것을 담는 type이며 `<functional>`에 있다.

```cpp
class ThreadPool {
 public:
  explicit ThreadPool(int thread_count);
  ~ThreadPool();  // 남은 일을 끝내고 thread를 멈춘다.
  ThreadPool(const ThreadPool&) = delete;
  ThreadPool& operator=(const ThreadPool&) = delete;

  void Submit(std::function<void()> task);

 private:
  void Work();  // thread마다 실행하는 반복

  std::mutex mutex_;
  std::condition_variable wake_;
  std::queue<std::function<void()>> tasks_;
  bool stopping_{false};
  std::vector<std::jthread> workers_;  // 반드시 마지막에 선언한다.
};
```

member는 선언의 **반대 순서**로 사라진다. `workers_`가 마지막이어야 mutex와 queue가 살아 있는 동안 thread가 끝난다.

## 단계

1. thread 1개로 만든다. `Work`는 queue가 빌 때까지 `wait`하고, 일을 하나 꺼내 실행한다.
2. destructor에서 `stopping_`을 `true`로 바꾸고 `notify_all()`로 모두 깨운다.
3. 멈추라고 해도 queue에 남은 일은 끝낸 뒤 끝나게 한다.
4. thread를 여러 개로 늘린다.
5. 모든 일이 끝날 때까지 기다리는 `Wait()`를 추가한다. queue가 비어도 실행 중인 일이 있을 수 있다.

## 힌트

- 일은 lock을 **푼 뒤에** 실행한다. lock을 잡은 채 실행하면 한 번에 하나만 돈다.
- `wait`의 조건은 "멈추라고 했거나, 일이 있다"이다.
- `stopping_`은 lock을 잡고 바꾼다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### lock을 푼 뒤에 일한다

lock을 잡은 채 일하면 thread가 여러 개여도 하나씩 돈다.

```cpp
// anti-pattern
const std::lock_guard<std::mutex> lock{mutex_};
tasks_.front()();
tasks_.pop();
```

```cpp
// 좋은 코드
std::function<void()> task;
{
  const std::lock_guard<std::mutex> lock{mutex_};
  task = std::move(tasks_.front());
  tasks_.pop();
}
task();
```

### thread를 detach하지 않는다

`detach`한 thread는 pool이 사라진 뒤에도 member를 건드릴 수 있다.

```cpp
// anti-pattern
std::thread{[this] { Work(); }}.detach();
```

```cpp
// 좋은 코드
workers_.emplace_back([this] { Work(); });
// std::jthread는 사라질 때 join한다
```

## 확인하기

- [ ] 위 예제가 매번 `500500`을 출력한다.
- [ ] 일을 하나도 넣지 않아도 프로그램이 끝난다.
- [ ] thread 4개에 0.1초 걸리는 일 8개를 넣으면 약 0.2초가 걸린다. 일 안에서 `std::this_thread::sleep_for`를 쓴다.
- [ ] 일 안에서 `Submit`을 불러도 멈추지 않는다. `Wait()`는 새로 넣은 일까지 기다린다.
- [ ] `-fsanitize=thread`로 build해 실행해도 경고가 없다.

마지막 확인은 GCC나 Clang에서 한다. address sanitizer와 함께 켤 수 없으므로 따로 build한다.

```bash
g++ -std=c++20 -g -fsanitize=thread -pthread projects/thread-pool/*.cc -o pool-tsan
```

```bash
./pool-tsan
```

## 더 해 보기

- `Submit`이 `std::future`로 결과를 돌려주게 한다. `std::packaged_task`를 찾아본다.
