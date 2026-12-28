# 14. 컨셉

template에 넣을 수 있는 type의 조건을 적는다.

## concept

```cpp
template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
T Twice(T value) { return value * 2; }
```

`Twice("hi")`는 `Number`가 아니라서 compile error가 난다. 조건이 없을 때보다
error message가 짧고 분명하다. `std::integral`, `std::same_as` 같은 concept은
`<concepts>`에 있다.

## requires

```cpp
template <typename T>
concept HasSize = requires(const T& value) {
  { value.size() } -> std::convertible_to<std::size_t>;
};
```

"`value.size()`를 쓸 수 있고, 결과를 `std::size_t`로 바꿀 수 있다"는 조건이다.

## if constexpr

```cpp
if constexpr (HasSize<T>) {
  return value.size();  // HasSize인 T에서만 compile된다.
} else {
  return 1;
}
```

조건을 compile할 때 정하고, 고르지 않은 쪽은 code를 만들지 않는다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 조건을 concept으로 적는다

조건 없는 template에 맞지 않는 type을 넣으면 본문 깊은 곳에서 error가 난다.

```cpp
// anti-pattern
template <typename T>
T Half(T value) {
  return value / 2;
}
```

```cpp
// 좋은 코드
template <std::integral T>
T Half(T value) {
  return value / 2;
}
```

### standard concept을 먼저 찾는다

`<concepts>`에 있는 조건을 다시 만들면 빠진 type이 생긴다.

```cpp
// anti-pattern
template <typename T>
concept Whole = std::same_as<T, int> ||
                std::same_as<T, long>;
```

```cpp
// 좋은 코드
template <typename T>
concept Whole = std::integral<T>;
```

## 연습

`exercises/`만 고친다. 아래쪽의 `template ...` 줄은 그대로 둔다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/number.cc` | `Number` concept | 수인 type 고르기 |
| `exercises/addable.cc` | `Addable` concept | `+`의 결과가 `T`인 type |
| `exercises/size_of.cc` | `SizeOf` | `size()`가 있으면 그 값 |
| `exercises/kind.cc` | `Kind` | type의 종류를 string으로 |

```bash
ctest --test-dir build -R 14-concepts.exercises --output-on-failure
```

## 점검 질문

1. concept이 없으면 error message는 어떻게 달라지는가?
2. `requires` 안의 식은 실행되는가?
3. `if constexpr`과 `if`는 무엇이 다른가?
