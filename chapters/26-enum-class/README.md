# 26. enum class

"빨강, 초록, 파랑 중 하나"처럼 정해진 몇 가지 값을 나타낼 때 `enum class`를 쓴다.
`0`, `1`, `2`로 적는 것보다 읽기 쉽고, 다른 값과 섞이지 않는다.

## 만들고 쓰기

```cpp
enum class Color { kRed, kGreen, kBlue };

const Color color{Color::kGreen};
if (color == Color::kGreen) {
  std::cout << "초록\n";
}
```

- `kRed` 같은 이름을 enumerator라고 한다. 이름 앞에 `Color::`를 붙인다.
- `int`와 저절로 바뀌지 않는다. `color + 1`은 compile error다.

## switch

```cpp
switch (color) {
  case Color::kRed:
    return "빨강";
  case Color::kGreen:
    return "초록";
  case Color::kBlue:
    return "파랑";
}
```

`default`를 쓰지 않으면, `case`를 빠뜨렸을 때 GCC와 Clang이 `-Wall`에서 warning을
낸다.

## integer와 바꾸기

enumerator에는 앞에서부터 `0`, `1`, `2`가 붙는다. 값을 직접 정할 수도 있다.

```cpp
enum class Coin { kTen = 10, kFifty = 50 };

const int value{static_cast<int>(Coin::kFifty)};  // 50
const Color color{static_cast<Color>(2)};         // Color::kBlue
```

`static_cast`로 integer를 바꿀 때는 있는 enumerator의 값인지 먼저 확인한다.

## using enum (C++20)

```cpp
bool IsWeekend(Day day) {
  using enum Day;
  return day == kSat || day == kSun;
}
```

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 숫자 대신 enum class

`2`가 무슨 색인지 알 수 없고, 없는 값도 들어간다.

```cpp
// anti-pattern
void Paint(int color);
// Paint(2);
```

```cpp
// 좋은 코드
enum class Color { kRed, kBlue };
void Paint(Color color);
```

### switch에 default를 두지 않는다

모든 enumerator를 적고 `default`를 빼면, 값을 추가했을 때 warning이 난다.

```cpp
// anti-pattern
switch (c) {
  case C::kA: break;
  default: break;
}
```

```cpp
// 좋은 코드
switch (c) {
  case C::kA: break;
  case C::kB: break;
}
```

## 연습

| 파일 | 만들 것 | 하는 일 |
|---|---|---|
| `exercises/traffic_light.cc` | `After` | 신호가 여러 번 바뀐 뒤의 색 |
| `exercises/turn.cc` | `Turn` | 90도씩 돌기 |
| `exercises/coins.cc` | `TotalValue` | 동전 합계 |
| `exercises/command.cc` | `ParseCommand` | string을 enumerator로 바꾸기 |

약속은 `tests/`의 `.h` 파일에 있다.

```bash
ctest --test-dir build -R 26-enum-class.exercises --output-on-failure
```

## 점검 질문

1. `int` 대신 `enum class`를 쓰면 무엇이 좋은가?
2. `switch`에서 `default`를 쓰지 않으면 어떤 도움을 받는가?
3. `-1 % 4`의 값은 무엇인가?
