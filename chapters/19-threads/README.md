# 19. 스레드

여러 흐름이 동시에 실행되게 한다.

## jthread

```cpp
{
  const std::jthread worker{[] { /* 다른 thread에서 실행 */ }};
}  // worker가 끝날 때까지 기다린 뒤 지나간다(join).
```

## data race와 mutex

여러 thread가 같은 값을 동시에 바꾸면 결과가 틀린다. 정해진 동작이 없는 상태다.

```cpp
std::mutex mutex;
{
  const std::lock_guard<std::mutex> lock{mutex};  // 잠그기
  ++count;
}  // 풀기
```

## condition_variable

값이 준비될 때까지 잠들어 기다린다.

```cpp
std::unique_lock<std::mutex> lock{mutex_};
not_empty_.wait(lock, [this] { return !messages_.empty(); });
```

넣는 쪽은 `notify_one()`으로 깨운다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### lock은 guard로 잡는다

직접 `lock`하고 `unlock`하면 중간에 `return`할 때 잠긴 채 남는다.

```cpp
// anti-pattern
m.lock();
++count;
m.unlock();
```

```cpp
// 좋은 코드
const std::lock_guard<std::mutex> lock{m};
++count;
```

### wait에는 조건을 준다

`condition_variable`은 알리지 않아도 깨어날 수 있고, 먼저 보낸 알림은 놓친다. 조건을 함께 주면 둘 다 해결된다.

```cpp
// anti-pattern
std::unique_lock<std::mutex> lock{m};
cv.wait(lock);
```

```cpp
// 좋은 코드
std::unique_lock<std::mutex> lock{m};
cv.wait(lock, [&] { return ready; });
```

## 연습

`exercises/`만 고친다. `MessageQueue`는 완성하기 전에는 test가 틀린 값을 받는다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/parallel_sum.cc` | `ParallelSum` | 나눠서 더하기 |
| `exercises/counter.cc` | `Counter` | mutex로 보호 |
| `exercises/message_queue.cc` | `MessageQueue` | 기다리는 queue |
| `exercises/parallel_squares.cc` | `ParallelSquares` | 값마다 thread |

```bash
ctest --test-dir build -R 19-threads.exercises --output-on-failure
```

test가 통과해도 data race가 없다는 뜻은 아니다. `-fsanitize=thread`로 확인할 수 있다.

## 점검 질문

1. data race는 언제 생기는가?
2. `lock_guard`는 언제 잠금을 푸는가?
3. `jthread`와 `thread`는 무엇이 다른가?
