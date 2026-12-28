# 15. 컴파일 타임 계산

실행하기 전에, compile하는 동안 값을 계산한다.

## constexpr function

```cpp
constexpr int Square(int n) { return n * n; }

constexpr int kArea{Square(4)};  // compile할 때 16
int n{5};
Square(n);                       // 실행할 때 계산
```

`constexpr` function은 두 경우에 모두 쓸 수 있다. `std::array`의 크기처럼 compile
할 때 값이 필요한 곳에 쓸 수 있다.

## static_assert

```cpp
static_assert(Square(3) == 9);
```

조건이 거짓이면 compile error가 난다. 실행하지 않고 확인하는 test다.

## consteval

```cpp
consteval int Cube(int n) { return n * n * n; }
```

반드시 compile할 때 계산한다. `Cube(n)`처럼 실행할 때만 아는 값을 넘기면 compile
error다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 고정된 값은 constexpr

compile할 때 알 수 있는 값은 `constexpr`로 두면 `static_assert`와 array 크기에 쓸 수 있다.

```cpp
// anti-pattern
int seconds{60 * 60 * 24};
```

```cpp
// 좋은 코드
constexpr int kSeconds{60 * 60 * 24};
```

### macro 대신 constexpr

`SQUARE(1 + 2)`는 `1 + 2 * 1 + 2`가 되어 5가 나온다. `constexpr` function은 type을 확인하고 값을 계산한다.

```cpp
// anti-pattern
#define SQUARE(x) x * x
```

```cpp
// 좋은 코드
constexpr int Square(int x) {
  return x * x;
}
```

## 연습

`exercises/`의 `constexpr` function을 완성한다. 아래의 `...ForTest` function은
고치지 않는다. 완성한 뒤 `static_assert`를 직접 추가해 본다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/factorial.cc` | `Factorial` | n! |
| `exercises/is_prime.cc` | `IsPrime` | 소수 판별 |
| `exercises/gcd.cc` | `Gcd` | 최대공약수 |
| `exercises/fibonacci.cc` | `Fibonacci` | n번째 수 |

```bash
ctest --test-dir build -R 15-compile-time.exercises --output-on-failure
```

## 점검 질문

1. `constexpr`과 `consteval`은 무엇이 다른가?
2. `static_assert`는 언제 확인되는가?
3. `const`와 `constexpr` variable은 무엇이 다른가?
