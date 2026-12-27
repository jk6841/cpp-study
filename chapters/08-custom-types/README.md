# 08. 나만의 타입

## struct

관련 있는 값을 묶어 새 type을 만든다.

```cpp
struct Student {
  std::string name;
  int score{};
};

Student ada{.name = "Ada", .score = 90};
ada.score += 5;
```

`.name = `처럼 member 이름을 적는 방법은 C++20부터 쓸 수 있다.

## class와 member function

값과 그 값을 다루는 function을 함께 둔다.

```cpp
class Light {
 public:
  explicit Light(bool on) : on_{on} {}

  void Toggle() { on_ = !on_; }
  bool on() const { return on_; }

 private:
  bool on_;
};
```

- `public`: 밖에서 쓸 수 있다.
- `private`: class 안에서만 쓴다. data member 이름은 뒤에 `_`를 붙인다.
- constructor: 객체를 만들 때 한 번 실행한다. `: on_{on}`으로 member를 정한다.
- `const` member function: 객체를 바꾸지 않는다.
- `explicit`: `bool`이 `Light`로 저절로 바뀌지 않게 한다.

값을 그냥 묶으면 `struct`, 지켜야 할 규칙(잔액은 0 이상 등)이 있으면 `class`를
쓴다.

## class 밖에서 정의하기

선언은 header에, 내용은 `.cc`에 쓴다. 이때 `class이름::`을 붙인다.

```cpp
void Light::Toggle() { on_ = !on_; }
```

## 연습

type 선언은 `tests/`의 header에 있다. `exercises/`만 고친다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/larger.cc` | `Larger(a, b)` | 더 넓은 사각형. 같으면 `a` |
| `exercises/best_student.cc` | `BestStudent(students)` | 최고 점수 학생 이름 |
| `exercises/counter.cc` | `Counter` | 증가, 감소, reset. 0 미만 금지 |
| `exercises/bank_account.cc` | `BankAccount` | 입금과 출금. 잔액 0 이상 |

```bash
ctest --test-dir build -R 08-custom-types.exercises --output-on-failure
```

## 점검 질문

1. `struct`와 `class`는 언제 어느 것을 쓰는가?
2. `balance_`를 `private`으로 두면 무엇이 좋은가?
3. `value()` 뒤의 `const`는 무슨 뜻인가?
