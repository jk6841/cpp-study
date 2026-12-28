# 12. 다형성

같은 호출이 객체의 실제 type에 따라 다르게 동작하게 만든다.

## 상속

```cpp
class Dog : public Animal {};  // Dog는 Animal이다.
```

`Dog`는 `Animal`의 member를 물려받고, `Animal&`가 필요한 곳에 넘길 수 있다.

## virtual function

```cpp
class Greeter {
 public:
  virtual ~Greeter() = default;
  virtual std::string Greet() const { return "Hello"; }
};

class KoreanGreeter : public Greeter {
 public:
  std::string Greet() const override { return "안녕"; }
};
```

`const Greeter&`로 `KoreanGreeter`를 받아 `Greet()`를 부르면 `"안녕"`이 나온다.
`virtual`이 없으면 reference의 type을 따라 `"Hello"`가 나온다. 다시 정의할 때는
`override`를 붙인다. 이름이나 parameter를 잘못 쓰면 compiler가 알려 준다.

## abstract class

```cpp
virtual int Area() const = 0;  // pure virtual function
```

이런 function이 있는 class는 객체를 만들 수 없고, 상속한 class가 내용을 채운다.

## pointer에 담기

서로 다른 type을 한 `vector`에 담으려면 base class의 smart pointer를 쓴다. 값으로
담으면 base 부분만 남는다(object slicing).

```cpp
std::vector<std::unique_ptr<Shape>> shapes;
shapes.push_back(std::make_unique<Square>(2));
```

base pointer로 지우므로 base class에는 `virtual` destructor가 필요하다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### override를 붙인다

`const`를 빠뜨리면 다시 정의한 것이 아니라 새 function이 된다. `override`가 있으면 compile error로 알 수 있다.

```cpp
// anti-pattern
struct B : A {
  int Area() { return 4; }  // const 빠짐
};
```

```cpp
// 좋은 코드
struct B : A {
  int Area() const override { return 4; }
};
```

### base는 virtual destructor

base pointer로 `delete`할 때 destructor가 `virtual`이 아니면 정해진 동작이 없다.

```cpp
// anti-pattern
struct Shape {
  virtual int Area() const = 0;
};
```

```cpp
// 좋은 코드
struct Shape {
  virtual ~Shape() = default;
  virtual int Area() const = 0;
};
```

## 연습

class 선언은 `tests/`의 header에 있다. `exercises/`만 고친다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/shapes.cc` | `Rectangle`, `Triangle` | `Area()`를 override |
| `exercises/total_area.cc` | `TotalArea` | 넓이의 합 |
| `exercises/animal.cc` | `Animal`, `Dog`, `Cat` | 소리와 소개 |
| `exercises/discount.cc` | 할인 class, `ApplyAll` | 규칙을 순서대로 적용 |

```bash
ctest --test-dir build -R 12-polymorphism.exercises --output-on-failure
```

## 점검 질문

1. `virtual`이 없으면 무엇이 달라지는가?
2. `override`를 붙이면 무엇이 좋은가?
3. base class의 destructor는 왜 `virtual`이어야 하는가?
