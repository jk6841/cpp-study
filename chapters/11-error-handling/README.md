# 11. 오류 처리

function이 일을 못 할 때 알리는 방법 세 가지를 배운다.

## optional: 값이 없을 수 있다

```cpp
std::optional<int> FindIndex(...);  // 못 찾으면 std::nullopt

const std::optional<int> index{FindIndex(numbers, 3)};
if (index.has_value()) {
  // *index로 꺼낸다.
}
index.value_or(-1);  // 없으면 -1
```

비어 있는 `optional`에 `*`를 쓰면 안 된다.

## variant: 여러 type 중 하나

```cpp
std::variant<int, std::string> id{7};
id = std::string{"A-7"};

if (const int* number{std::get_if<int>(&id)}; number != nullptr) {
  // int일 때
}
```

`std::holds_alternative<int>(id)`로 지금 type을 물을 수도 있다.

## exception: 던지고 잡기

```cpp
throw std::invalid_argument{"짝수가 아닙니다."};
```

```cpp
try {
  Half(3);
} catch (const std::invalid_argument& error) {
  std::cout << error.what();
}
```

`throw`하면 남은 statement를 건너뛰고 맞는 `catch`로 간다. 그 사이의 객체는
destructor가 실행되므로 RAII(9장)를 쓰면 자원이 새지 않는다. `catch`는 `const&`로
받는다.

## 고르는 법

| 상황 | 쓸 것 |
|---|---|
| 없는 것이 흔한 일이다 (검색) | `optional` |
| 결과의 모양이 몇 가지다 | `variant` |
| 드물고 그 자리에서 처리할 수 없다 | exception |

Google C++ Style Guide는 exception을 쓰지 않는다. 이 repository에서는 언어 기능을
배우려고 11장에서만 쓴다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 특별한 값 대신 optional

`-1` 같은 약속은 호출하는 쪽이 잊기 쉽다. `std::optional`은 "없을 수 있다"를 type에 적는다.

```cpp
// anti-pattern
// 못 찾으면 -1
int FindAge(const std::string& name);
```

```cpp
// 좋은 코드
std::optional<int> FindAge(
    const std::string& name);
```

### value() 전에 확인한다

비어 있는 `optional`에 `*`를 쓰면 정해진 동작이 없다. `value_or`나 `has_value`를 쓴다.

```cpp
// anti-pattern
std::cout << *age;
```

```cpp
// 좋은 코드
std::cout << age.value_or(0);
```

## 연습

선언은 `tests/`의 header에 있다. `exercises/`만 고친다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/find_index.cc` | `FindIndex` | index 또는 `nullopt` |
| `exercises/parse_number.cc` | `ParseNumber` | 숫자 string을 `int`로 |
| `exercises/describe.cc` | `Describe` | `variant`의 type에 따라 |
| `exercises/divide.cc` | `Divide` | 못 나누면 exception |

```bash
ctest --test-dir build -R 11-error-handling.exercises --output-on-failure
```

## 점검 질문

1. 못 찾았을 때 `-1` 대신 `optional`을 쓰면 무엇이 좋은가?
2. `throw` 뒤의 statement는 실행되는가?
3. `catch`를 `const&`로 받는 이유는 무엇인가?
