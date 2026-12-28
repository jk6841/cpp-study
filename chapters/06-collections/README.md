# 06. 여러 값 다루기

## vector

같은 type의 값을 여러 개 담는다. `<vector>`를 include한다.

```cpp
std::vector<int> scores{90, 75, 82};
scores.push_back(100);  // 뒤에 추가
```

| code | 뜻 |
|---|---|
| `scores.size()` | 개수 |
| `scores.empty()` | 비어 있는지 |
| `scores[0]` | 첫 번째 값 (번호는 0부터) |
| `scores.push_back(x)` | 뒤에 `x` 추가 |

`scores[scores.size()]`처럼 범위 밖을 읽으면 안 된다. error가 안 날 수도 있어
더 위험하다.

## string

여러 character를 담는다. `<string>`을 include한다.

```cpp
const std::string first{"Ada"};
const std::string full{first + " Lovelace"};
```

`size()`, `[]`, `empty()`를 `vector`처럼 쓴다. 한글 한 글자는 `char` 여러 개라서
여기서는 영어와 숫자만 다룬다.

## range-based for

처음부터 끝까지 하나씩 꺼낸다.

```cpp
for (const int score : scores) {
  total += score;
}
```

## const std::vector<int>&

연습의 parameter에 있는 `const ... &`는 "복사하지 않고 읽기만 한다"는 뜻이다.
`&`는 7장에서 자세히 배운다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 읽기만 하면 const&

`std::vector`를 값으로 받으면 호출할 때마다 원소를 모두 복사한다.

```cpp
// anti-pattern
int First(std::vector<int> v) {
  return v.empty() ? 0 : v[0];
}
```

```cpp
// 좋은 코드
int First(const std::vector<int>& v) {
  return v.empty() ? 0 : v[0];
}
```

### 번호가 필요 없으면 range-based for

번호로 돌면 `<=`를 쓰는 실수처럼 범위 밖을 읽기 쉽다.

```cpp
// anti-pattern
for (std::size_t i{0};
     i < scores.size(); ++i) {
  total += scores[i];
}
```

```cpp
// 좋은 코드
for (const int score : scores) {
  total += score;
}
```

## 연습

| 파일 | function | 할 일 |
|---|---|---|
| `exercises/largest.cc` | `Largest(numbers)` | 가장 큰 값. 비어 있으면 0 |
| `exercises/count_char.cc` | `CountChar(text, target)` | `target`이 나오는 횟수 |
| `exercises/is_palindrome.cc` | `IsPalindrome(text)` | 거꾸로 읽어도 같은지 |
| `exercises/even_numbers.cc` | `EvenNumbers(numbers)` | 짝수만 순서대로 모은 `vector` |

```bash
ctest --test-dir build -R 06-collections.exercises --output-on-failure
```

## 점검 질문

1. `vector`의 마지막 값의 번호는 무엇인가?
2. `Largest`에서 첫 최댓값을 0으로 두면 어떤 입력에서 틀리는가?
3. range-based `for`는 언제 쓰기 좋은가?
