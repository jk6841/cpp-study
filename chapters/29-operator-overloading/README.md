# 29. Operator overloading

내가 만든 type에도 `+`, `==`, `<`, `<<`를 쓸 수 있다. `operator+`처럼 `operator`
뒤에 기호를 붙인 function을 만들면 된다.

## + 와 ==

```cpp
struct Point {
  int x;
  int y;
};

Point operator+(Point left, Point right) {
  return {left.x + right.x, left.y + right.y};
}

const Point c{a + b};  // operator+(a, b)
```

뜻이 분명할 때만 만든다. `+`가 빼기를 하면 읽는 사람이 틀린다.

## member function으로 쓰기

```cpp
class Money {
 public:
  Money operator+(const Money& other) const;  // left는 자기 자신
  Money& operator+=(const Money& other);      // 자기 자신을 바꾸고 돌려준다
};
```

`operator+=`는 `return *this;`로 자기 자신의 reference를 돌려준다.

## 출력

```cpp
std::ostream& operator<<(std::ostream& out, Point point) {
  return out << '(' << point.x << ", " << point.y << ')';
}
```

받은 `out`을 돌려줘야 `std::cout << a << b`처럼 이어 쓸 수 있다.

## 비교: <=> (C++20)

```cpp
struct Version {
  int major;
  int minor;
  auto operator<=>(const Version&) const = default;
};
```

`= default` 한 줄로 `==`, `!=`, `<`, `<=`, `>`, `>=`를 모두 쓸 수 있다. member를
선언한 순서대로 비교한다.

`<=>`를 직접 작성하면 `<`, `<=`, `>`, `>=`만 생긴다. `==`는 따로 만든다.

```cpp
std::strong_ordering Money::operator<=>(const Money& other) const {
  return won_ <=> other.won_;
}
```

`std::sort`와 `std::set`은 `<`를 사용한다.

## 연습

| 파일 | 만들 것 | 하는 일 |
|---|---|---|
| `exercises/vec2.cc` | `+`, `-`, `==` | 좌표 계산 |
| `exercises/clock_time.cc` | `<<` | 시각 출력 |
| `exercises/money.cc` | `+`, `+=`, `==`, `<=>` | 금액 |
| `exercises/student.cc` | `<` | 순위 비교 |

약속은 `tests/`의 `.h` 파일에 있다.

```bash
ctest --test-dir build -R 29-operator-overloading.exercises --output-on-failure
```

## 점검 질문

1. `operator<<`는 왜 `out`을 돌려주는가?
2. `<=>`를 `= default`로 쓰면 어떤 순서로 비교하는가?
3. `<=>`를 직접 작성하면 `==`도 생기는가?
