# 13. 템플릿

type만 다르고 내용이 같은 code를 한 번만 쓴다.

## function template

```cpp
template <typename T>
T Larger(const T& a, const T& b) {
  return a < b ? b : a;
}

Larger(3, 7);      // T는 int
Larger(2.5, 1.5);  // T는 double
```

`T`는 나중에 정하는 type이다. compiler가 호출을 보고 type마다 function을 만든다.
`Larger(3, 1.5)`처럼 type이 섞이면 `T`를 정하지 못해 compile error가 난다.

## class template

```cpp
template <typename T>
class Box {
 public:
  explicit Box(const T& value) : value_{value} {}
  const T& Value() const { return value_; }

 private:
  T value_;
};

const Box<int> number{7};
```

`std::vector<int>`의 `<int>`가 바로 이것이다.

## 어디에 쓰는가

compiler는 template의 내용을 볼 수 있어야 code를 만든다. 그래서 보통은 **header**에
전부 쓴다. 이 연습에서는 `.cc` 파일에 쓰고, 맨 아래 줄로 test가 쓸 type을 직접
지정한다(explicit instantiation).

```cpp
template int CountValue(const std::vector<int>&, const int&);
```

이 줄은 고치지 않는다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 복사한 function 대신 template

같은 본문을 type마다 복사하면 고칠 곳이 늘어난다.

```cpp
// anti-pattern
int Max(int a, int b) {
  return a < b ? b : a;
}
double Max(double a, double b) {
  return a < b ? b : a;
}
```

```cpp
// 좋은 코드
template <typename T>
T Max(const T& a, const T& b) {
  return a < b ? b : a;
}
```

### T는 const&로 받는다

`T`가 `std::string`이나 `std::vector`면 값으로 받을 때 복사된다.

```cpp
// anti-pattern
template <typename T>
bool Same(T a, T b) {
  return a == b;
}
```

```cpp
// 좋은 코드
template <typename T>
bool Same(const T& a, const T& b) {
  return a == b;
}
```

## 연습

선언은 `tests/`의 header에 있다. `exercises/`만 고친다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/max_of_three.cc` | `MaxOfThree` | 셋 중 가장 큰 값 |
| `exercises/count_value.cc` | `CountValue` | 같은 값의 개수 |
| `exercises/reversed.cc` | `Reversed` | 거꾸로 담은 vector |
| `exercises/stack.cc` | `Stack<T>` | `Push`, `Pop`, `Size` |

```bash
ctest --test-dir build -R 13-templates.exercises --output-on-failure
```

## 점검 질문

1. template은 언제 실제 code가 되는가?
2. template의 내용을 보통 header에 쓰는 이유는 무엇인가?
3. `Larger(3, 1.5)`는 왜 compile되지 않는가?
