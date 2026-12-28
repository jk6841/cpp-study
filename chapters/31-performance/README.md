# 31. 성능과 cache

같은 일도 방법에 따라 걸리는 시간이 크게 다르다. 먼저 맞게 만들고, 느리면 재고, 그다음
고친다.

## 1. 일의 양

값이 N개일 때 반복 횟수가 어떻게 늘어나는지 본다.

| 방법 | 표기 | N = 200000일 때 |
|---|---|---|
| 한 번 훑기 | O(N) | 20만 번 |
| 모든 쌍 보기 | O(N²) | 약 200억 번 |

- **hash set**: 본 값을 `std::unordered_set`에 넣으면 다시 찾을 때 훑지 않는다.
- **prefix sum**: 앞에서부터의 합을 미리 구해 두면 구간의 합은 뺄셈 한 번이다.

## 2. Cache

CPU는 memory를 한 칸씩이 아니라 **cache line**(보통 64 byte) 단위로 가져온다. 이웃한
값을 이어서 읽으면 이미 가져온 값을 쓰게 되어 빠르다.

```cpp
grid[row * cols + col]  // row를 바깥 반복으로 두면 옆 칸을 이어서 읽는다
```

`std::vector`는 값이 이어져 있어 훑기에 빠르다. node가 흩어지는 `std::list`는 보통 느리다.

## 3. 불필요한 일 줄이기

- 개수를 알면 `reserve`로 memory를 미리 잡는다.
- 큰 값은 `const&`, `std::string_view`, `std::span`으로 받는다.

## 4. 재기

성능은 Release build에서 잰다. 지금까지의 build는 sanitizer가 켜져 있어 훨씬 느리다.

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release -DSTUDY_SANITIZE=OFF
```

```bash
cmake --build build-release --target 31-performance.examples.traversal
```

```bash
./build-release/31-performance.examples.traversal
```

시간은 `std::chrono::steady_clock`으로 잰다. 결과는 computer마다 다르므로 여러 번
실행해 비교한다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 개수를 알면 reserve

`push_back`만 하면 꽉 찰 때마다 모든 원소를 새 memory로 옮긴다.

```cpp
// anti-pattern
std::vector<int> v;
for (int i{0}; i < n; ++i) {
  v.push_back(i);
}
```

```cpp
// 좋은 코드
std::vector<int> v;
v.reserve(static_cast<std::size_t>(n));
for (int i{0}; i < n; ++i) {
  v.push_back(i);
}
```

### 재지 않고 고치지 않는다

읽기 어려운 code로 바꾸기 전에 Release build에서 재고, 바꾼 뒤 다시 잰다.

```cpp
// anti-pattern
const int y{x >> 1};  // 빠를 것 같아서
```

```cpp
// 좋은 코드
const int y{x / 2};  // 뜻대로 쓴다
```

## 연습

| 파일 | 만들 것 | 하는 일 |
|---|---|---|
| `exercises/row_sums.cc` | `RowSums` | 표의 줄마다 합 |
| `exercises/squares.cc` | `Squares` | `reserve` 쓰기 |
| `exercises/pair_sum.cc` | `HasPairWithSum` | O(N)으로 찾기 |
| `exercises/range_sums.cc` | `RangeSums` | prefix sum |

약속은 `tests/`의 `.h` 파일에 있다. 큰 입력의 test는 10초를 넘으면 실패한다.

```bash
ctest --test-dir build -R 31-performance.exercises --output-on-failure
```

## 점검 질문

1. 모든 쌍을 보는 방법은 값이 10배가 되면 반복이 몇 배가 되는가?
2. 표를 row 순서로 읽는 것이 보통 더 빠른 이유는?
3. 성능을 재기 전에 build 설정에서 무엇을 확인해야 하는가?
