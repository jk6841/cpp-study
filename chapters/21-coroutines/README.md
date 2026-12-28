# 21. 코루틴

중간에 멈췄다가 이어서 실행하는 function이다.

Google Style Guide는 coroutine을 제한한다. 이 repository에서는 동작 원리를 배우기 위해
21장에서만 쓴다.

## co_yield

```cpp
Generator<int> Range(int first, int last) {
  for (int i{first}; i < last; ++i) {
    co_yield i;  // 값을 내고 멈춘다.
  }
}

Generator<int> numbers{Range(1, 4)};
while (numbers.Next()) {
  numbers.Value();  // 1, 2, 3
}
```

`co_yield`, `co_await`, `co_return` 중 하나가 있으면 coroutine이다. 필요할 때만 다음
값을 만들기 때문에 끝없는 반복문도 쓸 수 있다.

## co_await

```cpp
co_await std::suspend_always{};  // 여기서 멈추고 부른 쪽으로 돌아간다.
```

## promise_type과 handle

C++20에는 `Generator`가 없어서 return type을 직접 만든다. compiler는 그 안의
`promise_type`을 보고 언제 멈출지 정한다. `std::coroutine_handle`의 `resume()`으로
이어서 실행하고, `destroy()`로 지운다. `examples/generator.cc`와
`tests/generator.h`를 읽어 본다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### coroutine에 임시 값의 reference

coroutine은 나중에 이어서 실행한다. reference parameter의 원본이 그때까지 살아 있다는 보장이 없으므로 값으로 받는다.

```cpp
// anti-pattern
Task Print(const std::string& text);
```

```cpp
// 좋은 코드
Task Print(std::string text);
```

### handle은 destroy한다

coroutine의 상태는 heap에 있다. handle을 가진 type의 destructor에서 `destroy()`를 부른다.

```cpp
// anti-pattern
struct Owner {
  std::coroutine_handle<> handle;
};
```

```cpp
// 좋은 코드
struct Owner {
  std::coroutine_handle<> handle;
  ~Owner() {
    if (handle) handle.destroy();
  }
};
```

## 연습

`exercises/`의 coroutine을 완성한다. 처음에 있는 `co_return;`은 지운다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/range.cc` | `Range` | 범위의 수 |
| `exercises/fibonacci.cc` | `Fibonacci` | 끝없는 수열 |
| `exercises/digits.cc` | `Digits` | 뒤 자리부터 |
| `exercises/collatz.cc` | `Collatz` | 1이 될 때까지 |

```bash
ctest --test-dir build -R 21-coroutines.exercises --output-on-failure
```

## 점검 질문

1. function이 coroutine이 되는 조건은 무엇인가?
2. `co_yield` 다음의 code는 언제 실행되는가?
3. 끝없는 반복문이 있는 `Fibonacci`는 왜 멈추지 않는 문제가 없는가?
