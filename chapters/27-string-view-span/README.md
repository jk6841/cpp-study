# 27. string_view와 span

둘 다 데이터를 **복사하지 않고 보기만** 하는 type이다. function의 parameter로 쓴다.

## std::string_view

```cpp
void Print(std::string_view text) { std::cout << text << '\n'; }

const std::string name{"Ada"};
Print(name);     // std::string
Print("Grace");  // 큰따옴표 string
```

`const std::string&`로 받으면 `"Grace"`를 넘길 때 `std::string`이 새로 만들어진다.
`std::string_view`는 만들지 않는다.

```cpp
const std::string_view text{"hello world"};
text.size();                 // 11
text.substr(0, 5);           // "hello" (복사하지 않는다)
text.find(' ');              // 5
text.find_first_not_of(' '); // 0
```

찾지 못하면 `std::string_view::npos`가 나온다.

## std::span

이어져 있는 값들을 본다. `vector`도 array도 받는다.

```cpp
int Sum(std::span<const int> values);  // 읽기만
void Clear(std::span<int> values);     // 원래 값을 바꿀 수 있다
```

`first(n)`, `last(n)`, `subspan(start, count)`로 일부만 볼 수 있다. 범위를 벗어난
수를 넣으면 안 된다.

## 원본이 살아 있어야 한다

```cpp
std::string_view Bad() {
  const std::string text{"temporary"};
  return text;  // text는 여기서 사라진다. 돌려준 view는 쓸 수 없다.
}
```

보기만 하는 type은 오래 보관하지 않는다. 원본보다 오래 남으면 안 된다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### string_view를 돌려줄 때 주의

돌려준 view가 가리키는 `std::string`은 function이 끝나며 사라진다.

```cpp
// anti-pattern
std::string_view Name() {
  const std::string s{"Ada"};
  return s;
}
```

```cpp
// 좋은 코드
std::string Name() {
  const std::string s{"Ada"};
  return s;
}
```

### 읽기는 span<const T>

`std::span<int>`는 원본을 바꿀 수 있고 `const` vector를 받지 못한다.

```cpp
// anti-pattern
int Sum(std::span<int> values);
```

```cpp
// 좋은 코드
int Sum(std::span<const int> values);
```

## 연습

| 파일 | 만들 것 | 하는 일 |
|---|---|---|
| `exercises/count_char.cc` | `CountChar` | character 세기 |
| `exercises/first_word.cc` | `FirstWord` | 첫 단어 |
| `exercises/sum_span.cc` | `Sum` | 합 |
| `exercises/clear_negatives.cc` | `ClearNegatives` | 음수를 0으로 |

약속은 `tests/`의 `.h` 파일에 있다.

```bash
ctest --test-dir build -R 27-string-view-span.exercises --output-on-failure
```

## 점검 질문

1. `const std::string&`와 `std::string_view`는 무엇이 다른가?
2. `std::span<const int>`와 `std::span<int>`는 무엇이 다른가?
3. 지역 `std::string`을 `std::string_view`로 돌려주면 왜 안 되는가?
