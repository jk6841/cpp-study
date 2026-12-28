# 09. 객체의 일생

## 생성과 소멸

객체는 만들 때 constructor, 사라질 때 **destructor**(`~이름`)가 실행된다.
block `{ }`을 벗어나면 안에서 만든 객체는 **만든 순서의 반대로** 사라진다.

```cpp
{
  const Noisy first{"first"};
  const Noisy second{"second"};
}  // second 소멸, 그다음 first 소멸
```

## RAII

자원(memory, 파일, lock)을 constructor에서 얻고 destructor에서 돌려준다.
중간에 `return`해도 저절로 정리된다. `std::vector`와 `std::string`이 이렇게
동작한다.

## new와 delete

```cpp
int* one{new int{5}};
int* many{new int[10]{}};
delete one;
delete[] many;
```

`new`한 것은 정확히 한 번 `delete`해야 한다. 빠뜨리면 memory leak, 두 번 하면
프로그램이 망가진다. 실제 code에서는 `vector`나 10장의 smart pointer를 쓴다.
여기서는 원리를 배우려고 직접 쓴다.

## 복사

pointer를 가진 class를 그대로 복사하면 두 객체가 같은 곳을 가리켜 두 번
`delete`한다. destructor를 직접 쓰면 다음 두 가지도 함께 정한다.

```cpp
IntArray(const IntArray& other);             // 복사 constructor
IntArray& operator=(const IntArray& other);  // 복사 대입
```

대입에서는 `a = a;`도 안전해야 한다.

## 이동

곧 버릴 객체의 자원은 복사하지 않고 가져올 수 있다.

```cpp
Box moved{std::move(source)};
```

`Box(Box&& other)`는 `other`의 pointer를 가져오고 `other`를 `nullptr`로 만든다.
`std::exchange(other.data_, nullptr)`를 쓰면 한 번에 된다. `std::move`는 옮기는
것이 아니라 "옮겨도 된다"고 표시한다.

대부분의 class는 `vector`, `string` 같은 member만 두어 destructor, 복사, 이동을
직접 쓰지 않는다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### new와 delete를 직접 쓰지 않는다

`delete`까지 가지 못하는 길이 하나라도 있으면 memory가 샌다. destructor가 정리하는 type을 쓴다.

```cpp
// anti-pattern
bool Run(int n) {
  int* data{new int[10]{}};
  if (n < 0) return false;  // leak
  delete[] data;
  return true;
}
```

```cpp
// 좋은 코드
bool Run(int n) {
  std::vector<int> data(10);
  if (n < 0) return false;
  return true;
}
```

### 정리를 직접 쓰지 않는 class

`std::string`, `std::vector` member를 두면 destructor, 복사, 이동을 직접 쓸 필요가 없다.

```cpp
// anti-pattern
class Names {
  std::string* data_;
  int size_;
};
```

```cpp
// 좋은 코드
class Names {
  std::vector<std::string> data_;
};
```

## 연습

class 선언은 `tests/`의 header에 있다. `exercises/`만 고친다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/tracker.cc` | `Tracker` | 살아 있는 객체 수를 센다 |
| `exercises/scope_log.cc` | `ScopeLog` | 생성과 소멸을 기록한다 |
| `exercises/int_array.cc` | `IntArray` | `new[]`, 복사 |
| `exercises/box.cc` | `Box` | 이동 |

```bash
ctest --test-dir build -R 09-object-lifetime.exercises --output-on-failure
```

AddressSanitizer(기본으로 켜짐)가 두 번 `delete`, leak 같은 실수를 알려 준다.

## 점검 질문

1. 같은 block의 두 객체는 어떤 순서로 사라지는가?
2. `IntArray`에 복사 constructor가 없으면 무슨 일이 생기는가?
3. `std::move` 뒤의 객체는 어떻게 다뤄야 하는가?
