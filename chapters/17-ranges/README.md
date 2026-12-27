# 17. 레인지

범위를 통째로 다루고, 처리 단계를 `|`로 잇는다.

Google Style Guide는 range views를 제한한다. 이 repository에서는 배우기 위해 17장에서만
쓴다.

## ranges 알고리즘

```cpp
std::ranges::sort(numbers);  // std::sort(numbers.begin(), numbers.end())
```

## view

```cpp
auto result{numbers |
            std::views::filter([](int n) { return n % 2 == 0; }) |
            std::views::transform([](int n) { return n * n; })};
```

view는 원본을 복사하거나 바꾸지 않는다. **꺼낼 때** 하나씩 계산한다(lazy). 원본이
먼저 사라지면 view를 쓸 수 없다.

| view | 하는 일 |
|---|---|
| `filter` | 조건에 맞는 것만 |
| `transform` | 하나씩 바꾸기 |
| `take`, `drop_while` | 앞에서 자르기 |
| `reverse` | 뒤에서부터 |
| `iota` | 연속한 수 만들기 |

## 연습

`exercises/`만 고친다. 결과는 `vector`에 `push_back`으로 담는다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/even_squares.cc` | `EvenSquares` | 짝수의 제곱 |
| `exercises/first_positives.cc` | `FirstPositives` | 양수 최대 세 개 |
| `exercises/reversed_doubles.cc` | `ReversedDoubles` | 뒤에서부터 두 배 |
| `exercises/skip_leading.cc` | `SkipLeading` | 앞부분 건너뛰기 |

```bash
ctest --test-dir build -R 17-ranges.exercises --output-on-failure
```

## 점검 질문

1. view는 언제 계산하는가?
2. `filter`를 거치면 원본 `vector`는 바뀌는가?
3. `std::ranges::sort`는 `std::sort`와 무엇이 다른가?
