# 16. 알고리즘

자주 하는 반복은 `<algorithm>`의 function으로 한다.

## 반복자(iterator)

`begin()`은 첫 원소를, `end()`는 **마지막 다음**을 가리킨다. 알고리즘은 이 둘로
범위를 받는다.

```cpp
std::sort(scores.begin(), scores.end());
const auto found{std::find(scores.begin(), scores.end(), 80)};
if (found != scores.end()) { /* *found로 꺼낸다. */ }
```

## lambda

이름 없는 function이다. `[]` 안에 바깥 variable을 적으면 안에서 쓸 수 있다.

```cpp
std::count_if(scores.begin(), scores.end(),
              [limit](int s) { return s >= limit; });
```

## 자주 쓰는 것

| function | 하는 일 |
|---|---|
| `std::sort` | 정렬 |
| `std::find`, `std::find_if` | 찾기 |
| `std::count_if` | 조건에 맞는 개수 |
| `std::accumulate` (`<numeric>`) | 합 |
| `std::erase_if` (`<vector>`) | 조건에 맞는 원소 지우기 |

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 직접 돌기 전에 algorithm

반복문은 끝까지 읽어야 뜻을 알 수 있다. `std::count_if`는 이름만으로 알 수 있다.

```cpp
// anti-pattern
int count{0};
for (const int n : v) {
  if (n > 0) ++count;
}
```

```cpp
// 좋은 코드
const auto count{std::count_if(
    v.begin(), v.end(),
    [](int n) { return n > 0; })};
```

### find의 결과를 확인한다

`end()`는 값이 없는 위치라서 `*`를 쓰면 안 된다.

```cpp
// anti-pattern
auto it{std::find(v.begin(), v.end(), 3)};
std::cout << *it;
```

```cpp
// 좋은 코드
auto it{std::find(v.begin(), v.end(), 3)};
if (it != v.end()) {
  std::cout << *it;
}
```

## 연습

`exercises/`만 고친다. 직접 반복문을 쓰기 전에 알고리즘을 찾아 본다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/sort_descending.cc` | `SortDescending` | 큰 값부터 정렬 |
| `exercises/remove_odds.cc` | `RemoveOdds` | 홀수 지우기 |
| `exercises/first_negative.cc` | `FirstNegative` | 첫 음수의 index |
| `exercises/count_longer.cc` | `CountLonger` | 긴 string 세기 |

```bash
ctest --test-dir build -R 16-algorithms.exercises --output-on-failure
```

## 점검 질문

1. `end()`는 무엇을 가리키는가?
2. `find`가 값을 못 찾으면 무엇을 돌려주는가?
3. lambda의 `[]`는 어떤 일을 하는가?
