# 03. 조건문

## 비교와 논리 operator

비교의 결과는 `bool`(`true` 또는 `false`)이다.

| operator | 뜻 |
|---|---|
| `==` `!=` | 같다, 다르다 |
| `<` `<=` `>` `>=` | 크기 비교 |
| `&&` `\|\|` `!` | 그리고, 또는, 아니다 |

- `=`는 값을 넣고, `==`는 같은지 비교한다.
- `0 <= score <= 100`은 생각대로 동작하지 않는다.
  `0 <= score && score <= 100`으로 쓴다.
- `&&`는 왼쪽이 `false`면, `||`는 왼쪽이 `true`면 오른쪽을 계산하지 않는다.

## if

```cpp
if (score >= 90) {
  std::cout << "A\n";
} else if (score >= 80) {
  std::cout << "B\n";
} else {
  std::cout << "C\n";
}
```

위에서부터 검사해서 처음으로 `true`인 곳 하나만 실행한다. 그래서 순서가 중요하다.

## switch

하나의 integer나 `char` 값에 따라 갈라질 때 쓴다.

```cpp
switch (menu) {
  case 'a':
    std::cout << "추가\n";
    break;
  case 'q':
    std::cout << "종료\n";
    break;
  default:
    std::cout << "알 수 없는 메뉴\n";
    break;
}
```

`break`가 없으면 다음 `case`까지 이어서 실행한다.

## 입력 실패 확인

숫자를 기다리는데 글자가 들어오면 읽기에 실패한다. `std::cin >> score`를
조건으로 쓰면 성공했는지 알 수 있다.

```cpp
int score{};
if (!(std::cin >> score)) {
  std::cout << "잘못된 입력\n";
}
```

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### bool을 true와 비교하지 않는다

`== true`는 더하는 뜻이 없다. 이름을 잘 지으면 `if (passed)`가 문장처럼 읽힌다.

```cpp
// anti-pattern
if (passed == true) {
  std::cout << "합격\n";
}
```

```cpp
// 좋은 코드
if (passed) {
  std::cout << "합격\n";
}
```

### 조건을 그대로 값으로 쓴다

조건에 따라 `true`와 `false`를 나눠 넣는 `if`는 비교식 하나로 줄어든다.

```cpp
// anti-pattern
bool adult{false};
if (age >= 19) {
  adult = true;
}
```

```cpp
// 좋은 코드
const bool adult{age >= 19};
```

## 연습

`exercises/grade.cc`의 `Grade` function을 완성한다. 점수를 받아 grade를
돌려준다. 입력과 출력은 test가 맡으므로 `std::cin`, `std::cout`은 쓰지 않는다.

```cpp
char Grade(int score) {
  // score를 보고 return으로 결과를 돌려준다.
}
```

function은 5장에서 자세히 배운다. 지금은 두 가지만 알면 된다.

- `score`에는 test가 넣어 주는 점수가 들어 있다.
- `return 'A';`를 실행하면 결과가 `'A'`가 되고 function이 끝난다.

| score | 돌려주는 값 |
|---|---|
| 90–100 | `'A'` |
| 80–89 | `'B'` |
| 70–79 | `'C'` |
| 60–69 | `'D'` |
| 0–59 | `'F'` |
| 0보다 작거나 100보다 큰 값 | `'?'` |

test case는 `tests/grade_test.cc`에 있다. 채점하면 틀린 case가 모두 출력된다.

```bash
ctest --test-dir build -R 03-conditionals.exercises --output-on-failure
```

## 점검 질문

1. `if (x = 0)`과 `if (x == 0)`은 어떻게 다른가?
2. `score >= 60`을 가장 먼저 검사하면 어떤 문제가 생기는가?
3. `switch`에서 `break`를 빼면 어떻게 되는가?
