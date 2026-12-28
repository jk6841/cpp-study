# 25. Testing

test는 code가 약속대로 동작하는지 code로 확인한다. 지금까지는 주어진 test를 썼고,
이 장에서는 test를 직접 쓴다.

## 무엇을 넣어 볼까

| 종류 | 예 |
|---|---|
| 보통 값 | `5`, `{1, 2, 3}` |
| 경계 | `0`, `-1`, 범위의 양 끝 |
| 비어 있는 것 | 빈 `vector`, 빈 `string` |
| 특별한 규칙 | 100의 배수, 400의 배수 |

틀린 구현도 보통 값은 통과하는 일이 많다. 경계를 꼭 넣는다.

## 표로 쓰는 test

```cpp
const std::vector<Case> cases{{0, 0}, {1, 2}, {-3, -6}};
for (const Case& test : cases) {
  if (Twice(test.input) != test.expected) {
    ++failures;
  }
}
```

## GoogleTest

많이 쓰는 test library다.

```cpp
#include <gtest/gtest.h>

TEST(TwiceTest, DoublesPositiveNumber) { EXPECT_EQ(Twice(3), 6); }
```

| macro | 뜻 |
|---|---|
| `EXPECT_EQ(a, b)` | 같아야 한다. 실패해도 계속 |
| `ASSERT_EQ(a, b)` | 같아야 한다. 실패하면 그 test를 끝낸다 |
| `EXPECT_TRUE(x)` | 참이어야 한다 |

`examples/gtest/`를 build하고 실행한다. 처음에는 GoogleTest를 내려받는다.

```bash
cmake -S chapters/25-testing/examples/gtest -B build/gtest
```

```bash
cmake --build build/gtest
```

```bash
ctest --test-dir build/gtest --output-on-failure
```

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### expected를 직접 적는다

test가 구현과 같은 계산을 하면 구현이 틀려도 통과한다.

```cpp
// anti-pattern
const bool ok{Twice(n) == n * 2};
```

```cpp
// 좋은 코드
const bool ok{Twice(3) == 6};
```

### 경계값을 넣는다

실수는 0, 음수, 범위의 끝에서 많이 나온다.

```cpp
// anti-pattern
cases = {5, 7, 9};
```

```cpp
// 좋은 코드
cases = {0, 1, -1, 99, 100, 101};
```

## 연습

함수를 검사하는 함수를 작성한다. 여러 구현을 하나씩 넘겨받으므로, 맞는 구현에는
`true`, 틀린 구현에는 `false`를 돌려줘야 한다. 문제마다 구현 20개로 채점한다.

`abs_function`처럼 parameter로 받은 function은 보통 function처럼 `abs_function(-1)`로
부른다. 이런 type의 이름은 header의 `using` 줄에 있다.

| 파일 | 만들 것 | 검사할 것 |
|---|---|---|
| `exercises/check_abs.cc` | `CheckAbs` | 절댓값 |
| `exercises/check_clamp.cc` | `CheckClamp` | 범위 안으로 맞추기 |
| `exercises/check_leap_year.cc` | `CheckLeapYear` | 윤년 |
| `exercises/check_largest.cc` | `CheckLargest` | 가장 큰 값 |

약속은 `tests/`의 `.h` 파일에 있다. `_test.cc`는 풀기 전에 읽지 않는다.

```bash
ctest --test-dir build -R 25-testing.exercises --output-on-failure
```

## 점검 질문

1. 경계값 test는 왜 필요한가?
2. `EXPECT_EQ`와 `ASSERT_EQ`는 무엇이 다른가?
3. 항상 `false`를 돌려주는 검사는 왜 쓸모가 없는가?
