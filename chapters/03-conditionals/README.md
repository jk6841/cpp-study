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

## 연습

`exercises/grade.cc`: 점수를 입력받아 grade를 출력한다.

| 점수 | 출력 |
|---|---|
| 90–100 | `grade: A` |
| 80–89 | `grade: B` |
| 70–79 | `grade: C` |
| 60–69 | `grade: D` |
| 0–59 | `grade: F` |
| 그 밖의 숫자, 숫자가 아닌 입력 | `잘못된 입력` |

test case는 `grade.<case>.input`과 `grade.<case>.expected` 한 쌍씩이다.

## 점검 질문

1. `if (x = 0)`과 `if (x == 0)`은 어떻게 다른가?
2. `score >= 60`을 가장 먼저 검사하면 어떤 문제가 생기는가?
3. `switch`에서 `break`를 빼면 어떻게 되는가?
