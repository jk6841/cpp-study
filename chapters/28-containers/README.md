# 28. 더 많은 container

6장의 `vector`, 18장의 `map`에 이어 자주 쓰는 container를 배운다.

| container | 하는 일 |
|---|---|
| `std::set` | 겹치지 않는 값을 작은 것부터 보관 |
| `std::unordered_set` | 겹치지 않는 값을 순서 없이 보관. 보통 더 빠르다 |
| `std::unordered_map` | key로 값을 찾기. 순서 없음 |
| `std::priority_queue` | 가장 큰 값을 먼저 꺼내기 |

## set과 unordered_set

```cpp
std::unordered_set<int> seen;
const bool added{seen.insert(3).second};  // 새로 들어갔으면 true
seen.contains(3);                         // true (C++20)
seen.size();                              // 1
```

## unordered_map

```cpp
std::unordered_map<std::string, int> counts;
++counts["apple"];  // 없던 key는 0에서 시작한다.

for (const auto& [word, count] : counts) {
  std::cout << word << ' ' << count << '\n';
}
```

`unordered_` container를 도는 순서는 정해져 있지 않다. 순서가 필요하면 `map`,
`set`을 쓰거나 직접 정렬한다.

`counts["kiwi"]`는 읽기만 해도 key가 생긴다. 있는지만 볼 때는 `contains`를 쓴다.

## priority_queue

```cpp
std::priority_queue<int> queue;
queue.push(3);
queue.push(5);
queue.top();  // 5
queue.pop();  // 5를 없앤다.
```

작은 값을 먼저 꺼내려면 `std::greater<int>`를 쓴다.

```cpp
std::priority_queue<int, std::vector<int>, std::greater<int>> queue;
```

비어 있을 때 `top()`이나 `pop()`을 부르면 안 된다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 있는지만 볼 때 contains

`counts[word]`는 없는 key를 0으로 만든다. 읽기만 하는 곳에서는 `contains`를 쓴다.

```cpp
// anti-pattern
if (counts["kiwi"] == 0) {
}
```

```cpp
// 좋은 코드
if (!counts.contains("kiwi")) {
}
```

### 찾기가 잦으면 set

`std::find`는 값을 하나씩 비교한다. `std::unordered_set`은 보통 바로 찾는다.

```cpp
// anti-pattern
if (std::find(seen.begin(), seen.end(),
              x) == seen.end()) {
  seen.push_back(x);
}
```

```cpp
// 좋은 코드
set.insert(x);
```

## 연습

| 파일 | 만들 것 | 하는 일 |
|---|---|---|
| `exercises/count_unique.cc` | `CountUnique` | 서로 다른 값의 개수 |
| `exercises/first_repeated.cc` | `FirstRepeated` | 처음으로 다시 나온 값 |
| `exercises/most_frequent.cc` | `MostFrequent` | 가장 많이 나온 단어 |
| `exercises/top_k.cc` | `TopK` | 큰 값 k개 |

약속은 `tests/`의 `.h` 파일에 있다.

```bash
ctest --test-dir build -R 28-containers.exercises --output-on-failure
```

## 점검 질문

1. `set`과 `unordered_set`은 언제 각각 쓰는가?
2. `map[key]`로 있는지 확인하면 어떤 일이 생기는가?
3. `priority_queue`는 어떤 값을 먼저 꺼내는가?
