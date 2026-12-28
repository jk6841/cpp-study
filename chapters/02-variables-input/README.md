# 02. Variable과 입력

## Variable

Variable은 값을 담는 이름 붙은 상자다. 담을 값의 종류(type)를 먼저 정한다.

| Type | 담는 값 | 예 |
|---|---|---|
| `int` | integer | `int age{20};` |
| `double` | floating-point(소수점이 있는 수) | `double height{172.5};` |
| `char` | character 하나(영문, 숫자, 기호) | `char grade{'A'};` |
| `bool` | `true` 또는 `false` | `bool passed{true};` |

- Variable은 만들 때 `{}`로 값을 넣는다. 값 없이 `int x;`라고 쓰면 무엇이 들어 있을지 알 수 없다.
- `{}`는 값이 잘리는 것을 막는다. `int n{3.5};`는 compile error다.
- 바꾸지 않을 값에는 `const`를 붙인다.
- 한글 한 글자는 `char` 하나에 담기지 않는다. String은 6장에서 다룬다.

## Operator

`+ - * /`와 나머지 `%`를 쓴다. **Integer끼리 나누면 소수점 아래를 버린다.** `7 / 2`는 `3`이다.
Floating-point 결과가 필요하면 `static_cast<double>(7) / 2`처럼 바꿔서 계산한다.

## 입력과 formatted output

```cpp
int age{};
std::cin >> age;                          // 키보드에서 읽는다
std::cout << std::format("{}살\n", age);  // {} 자리에 값이 들어간다 (C++20)
std::cout << std::format("{:.2f}\n", 3.14159);  // 소수점 아래 2자리: 3.14
```

숫자를 기다리는데 글자를 입력하면 읽기에 실패한다. 처리 방법은 3장에서 다룬다.
`std::format`은 `#include <format>`이 필요하고, GCC 13 이상이어야 한다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 만들 때 값을 넣는다

값을 넣지 않은 variable을 읽으면 결과를 예상할 수 없다. 만들면서 `{}`로 값을 정한다.

```cpp
// anti-pattern
int total;
std::cout << total;
```

```cpp
// 좋은 코드
int total{0};
std::cout << total;
```

### 숫자에 이름을 붙인다

`1.1`만 보고는 무엇인지 알 수 없다. 바꾸지 않는 값은 `const` variable로 이름을 붙인다.

```cpp
// anti-pattern
std::cout << price * 1.1;
```

```cpp
// 좋은 코드
const double tax_rate{0.1};
std::cout << price * (1 + tax_rate);
```

## 연습

`exercises/score.cc`: 점수 세 개를 입력받아 합계와 평균을 출력한다.
`score.input`을 입력했을 때 `score.expected`와 똑같아야 한다.

## 점검 질문

1. `int x;`와 `int x{};`는 어떻게 다른가?
2. `7 / 2`와 `7.0 / 2`의 결과는 왜 다른가?
3. `const`를 붙인 variable에 새 값을 넣으면 어떻게 되는가?
