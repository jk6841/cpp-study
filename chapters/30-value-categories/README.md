# 30. Value category와 perfect forwarding

12장에서 배운 이동을 더 자세히 본다. 모든 expression은 lvalue이거나 rvalue다.

## lvalue와 rvalue

- **lvalue**: 이름이 있거나 주소를 얻을 수 있다. 예: `name`
- **rvalue**: 곧 없어지는 값이다. 예: `std::string{"Ada"}`, `name + "!"`, `42`

```cpp
void Show(const std::string& text);  // lvalue와 rvalue를 모두 받는다
void Show(std::string&& text);       // rvalue만 받는다. rvalue에는 이쪽이 우선
```

- `std::move(name)`은 아무것도 옮기지 않는다. `name`을 rvalue로 cast할 뿐이다.
  실제로 옮기는 것은 move constructor나 move assignment다.
- **이름이 있는 rvalue reference는 lvalue다.** `std::string&& r`의 `r`을 넘기면
  `&&`가 아닌 쪽이 불린다.
- `const` object에 `std::move`를 써도 옮겨지지 않고 복사된다.

## forwarding reference

template의 `T&&`는 lvalue와 rvalue를 모두 받는다.

```cpp
template <typename T>
void Relay(T&& value);
```

| 넘긴 것 | `T` | `value`의 type |
|---|---|---|
| `name` | `std::string&` | `std::string&` |
| `const` string | `const std::string&` | `const std::string&` |
| rvalue | `std::string` | `std::string&&` |

## std::forward

`value`는 이름이 있으므로 function 안에서는 lvalue다. 받은 그대로 넘기려면
`std::forward<T>`를 쓴다. 이것이 perfect forwarding이다.

```cpp
template <typename T>
void Relay(T&& value) {
  Show(std::forward<T>(value));
}
```

`std::vector`의 `emplace_back`이 이 방법으로 argument를 constructor에 넘긴다.

- 내가 더 쓰지 않을 object를 넘길 때는 `std::move`
- forwarding reference를 다음 function에 넘길 때는 `std::forward<T>`
- `return`하는 지역 variable에는 둘 다 쓰지 않는다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### return에 std::move를 쓰지 않는다

지역 variable을 `return`하면 compiler가 알아서 옮기거나 생략한다. `std::move`는 생략을 막는다.

```cpp
// anti-pattern
std::string Make() {
  std::string s{"Ada"};
  return std::move(s);
}
```

```cpp
// 좋은 코드
std::string Make() {
  std::string s{"Ada"};
  return s;
}
```

### 옮긴 object는 다시 읽지 않는다

옮긴 뒤의 object는 새 값을 넣거나 없애기만 한다.

```cpp
// anti-pattern
v.push_back(std::move(name));
std::cout << name;
```

```cpp
// 좋은 코드
v.push_back(std::move(name));
std::cout << v.back();
```

## 연습

| 파일 | 만들 것 | 하는 일 |
|---|---|---|
| `exercises/category.cc` | `Category` 3개 | 어느 overload가 불리는지 |
| `exercises/move_all.cc` | `MoveAll` | 복사 없이 옮기기 |
| `exercises/swap_items.cc` | `SwapItems` | 복사 없이 바꾸기 |
| `exercises/relay.cc` | `Relay` | 받은 그대로 넘기기 |

`tests/item.h`의 `Item`은 복사한 횟수를 센다. 약속은 `tests/`의 `.h` 파일에 있다.
`relay.cc` 끝의 세 줄은 고치지 않는다.

```bash
ctest --test-dir build -R 30-value-categories.exercises --output-on-failure
```

## 점검 질문

1. `std::move`는 실제로 무엇을 하는가?
2. `std::string&& r`에서 `r`은 lvalue인가 rvalue인가?
3. `std::forward<T>`가 없으면 무엇이 달라지는가?
