# 10. 스마트 포인터

`new`한 것을 직접 `delete`하면 빠뜨리거나 두 번 하기 쉽다. smart pointer는
destructor에서 대신 지운다 (9장의 RAII). `<memory>`에 있다.

## unique_ptr: 소유자가 하나

```cpp
auto value{std::make_unique<int>(5)};
std::unique_ptr<int> other{std::move(value)};  // 소유권 이동
```

복사할 수 없다. 옮긴 뒤의 `value`는 `nullptr`이다. 기본으로 이것을 쓴다.

## shared_ptr: 소유자가 여럿

```cpp
auto owner{std::make_shared<int>(10)};
std::shared_ptr<int> other{owner};  // use_count() == 2
```

마지막 소유자가 사라질 때 지운다. 정말 함께 소유해야 할 때만 쓴다.

## weak_ptr: 지켜보기만

```cpp
std::weak_ptr<int> watcher{owner};
if (std::shared_ptr<int> locked{watcher.lock()}; locked != nullptr) {
  // 아직 살아 있다.
}
```

소유자 수를 늘리지 않는다. 서로 `shared_ptr`로 가리키면 영원히 지워지지 않는데,
한쪽을 `weak_ptr`로 바꾸면 풀린다.

## 고르는 법

| 상황 | 쓸 것 |
|---|---|
| 값을 그대로 둘 수 있다 | 보통 variable, `vector` |
| 소유자가 하나 | `unique_ptr` |
| 소유자가 여럿 | `shared_ptr` |
| 빌려 보기만 한다 | reference, 일반 pointer |

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### new 대신 make_unique

일반 pointer는 누가 `delete`해야 하는지 알 수 없다. `std::unique_ptr`는 소유자가 분명하다.

```cpp
// anti-pattern
int* score{new int{90}};
// ...
delete score;
```

```cpp
// 좋은 코드
auto score{std::make_unique<int>(90)};
// delete가 필요 없다
```

### 보기만 하면 reference

`shared_ptr`를 값으로 받으면 읽기만 하는데도 소유자가 늘어난다. 값이 필요하면 `const&`로 받는다.

```cpp
// anti-pattern
int Read(std::shared_ptr<int> value) {
  return *value;
}
```

```cpp
// 좋은 코드
int Read(const int& value) {
  return value;
}
```

## 연습

선언은 `tests/`의 header에 있다. `exercises/`만 고친다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/make_sum.cc` | `MakeSum(numbers)` | 합을 `unique_ptr`로 |
| `exercises/inventory.cc` | `Inventory` | 소유권을 받고 넘긴다 |
| `exercises/share.cc` | `Share(value, count)` | 함께 소유한다 |
| `exercises/read_or.cc` | `ReadOr(weak, fallback)` | `lock()`으로 읽는다 |

```bash
ctest --test-dir build -R 10-smart-pointers.exercises --output-on-failure
```

## 점검 질문

1. `unique_ptr`는 왜 복사할 수 없는가?
2. `shared_ptr`는 언제 값을 지우는가?
3. `weak_ptr`는 어떤 문제를 풀어 주는가?
