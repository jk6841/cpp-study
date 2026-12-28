# 04. 반복문

같은 일을 여러 번 할 때 쓴다.

## while

조건이 `true`인 동안 반복한다. 처음부터 `false`면 한 번도 실행하지 않는다.

```cpp
int count{3};
while (count > 0) {
  std::cout << count << '\n';
  --count;
}
```

조건이 계속 `true`면 끝나지 않는다. 터미널에서는 `Ctrl+C`로 멈춘다.

## for

횟수를 세며 반복할 때 쓴다.

```cpp
for (int i{1}; i <= 9; ++i) {
  std::cout << i << '\n';
}
```

| 부분 | 언제 실행하는가 |
|---|---|
| `int i{1}` | 시작할 때 한 번 |
| `i <= 9` | 매번 반복 전에 검사 |
| `++i` | 매번 반복 후 (`i`를 1 늘림) |

`i`는 `for` 안에서만 쓸 수 있다.

## do while

먼저 한 번 실행하고 나서 조건을 검사한다.

```cpp
do {
  n /= 10;
  ++count;
} while (n != 0);
```

## break와 continue

- `break`: 반복문을 끝낸다.
- `continue`: 이번 차례의 남은 부분을 건너뛰고 다음 차례로 간다.

## 자주 하는 실수

- `<`와 `<=`를 헷갈리면 한 번 덜 하거나 더 한다. 첫 값과 마지막 값을 확인한다.
- 합이나 개수를 담는 variable은 반복문 **밖에서** initialization한다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 횟수가 정해지면 for

`while`로 세면 `++i`를 빠뜨려 끝나지 않는 반복이 되기 쉽고, `i`가 반복문 밖에 남는다.

```cpp
// anti-pattern
int i{0};
while (i < 5) {
  std::cout << i;
  ++i;
}
```

```cpp
// 좋은 코드
for (int i{0}; i < 5; ++i) {
  std::cout << i;
}
```

### 답을 찾으면 멈춘다

약수를 하나 찾으면 결과는 바뀌지 않는다. `break`로 끝내면 의도가 드러나고 일도 줄어든다.

```cpp
// anti-pattern
bool found{false};
for (int d{2}; d < n; ++d) {
  if (n % d == 0) {
    found = true;
  }
}
```

```cpp
// 좋은 코드
bool found{false};
for (int d{2}; d < n && !found; ++d) {
  found = n % d == 0;
}
```

## 연습

function의 본문을 완성한다. 입력과 출력은 test가 맡는다.

| 파일 | function | 할 일 |
|---|---|---|
| `exercises/sum.cc` | `int SumTo(int n)` | 1부터 `n`까지의 합. `n < 1`이면 0 |
| `exercises/digits.cc` | `int CountDigits(int n)` | 자릿수. 부호는 세지 않고 0은 1자리 |
| `exercises/prime.cc` | `bool IsPrime(int n)` | prime number인지 여부 |

```bash
ctest --test-dir build -R 04-loops.exercises --output-on-failure
```

틀린 case가 모두 출력된다. 10초 안에 끝나지 않으면 실패한다.

## 점검 질문

1. `for`와 `while`은 각각 언제 쓰기 좋은가?
2. `for (int i{0}; i < 5; ++i)`는 몇 번 반복하는가?
3. `break`와 `continue`는 어떻게 다른가?
