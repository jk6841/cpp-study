# 32. 자료구조 직접 만들기

standard library의 container가 안에서 어떻게 동작하는지 직접 만들어 본다. 실제
program에서는 standard library를 쓴다.

## 동적 array (`std::vector`)

값을 이어진 memory에 두고, 꽉 차면 더 큰 memory로 옮긴다.

```cpp
auto bigger{std::make_unique<int[]>(capacity * 2)};
// 값을 옮긴 뒤
data_ = std::move(bigger);  // 이전 memory는 저절로 해제된다
```

2배씩 늘리면 옮기는 일이 가끔만 생겨 `PushBack`은 평균 O(1)이다.

## Linked list (`std::forward_list`)

node마다 값과 다음 node를 가진다. `std::unique_ptr`가 다음 node를 소유한다.

```cpp
struct Node {
  int value;
  std::unique_ptr<Node> next;
};
```

앞에 넣기는 O(1)이고, 찾기는 처음부터 따라가므로 O(N)이다. node를 없앨 때는 그
node를 가리키는 `unique_ptr`를 다음 node로 바꾼다.

`unique_ptr`로 연결한 list는 없앨 때 node마다 destructor가 이어서 불린다. node가 아주
많으면 stack이 넘칠 수 있다.

## Ring queue

array의 끝에 닿으면 처음으로 돌아간다.

```cpp
const std::size_t back{(front_ + size_) % data_.size()};
```

꺼낼 때 값을 당기지 않고 `front_`만 옮긴다.

## Hash set (`std::unordered_set`)

key를 bucket 번호로 바꿔 그 bucket만 살펴본다. 같은 bucket에 온 key는 모아 둔다.

```cpp
const std::size_t index{static_cast<unsigned int>(key) % kBucketCount};
```

bucket 수가 그대로면 key가 많아질수록 느려진다. `std::unordered_set`은 bucket을 늘린다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 소유는 unique_ptr로

`new`한 node를 직접 연결하면 지우는 길마다 `delete`를 써야 한다.

```cpp
// anti-pattern
struct Node {
  int value;
  Node* next;
};
```

```cpp
// 좋은 코드
struct Node {
  int value;
  std::unique_ptr<Node> next;
};
```

### 음수 key는 먼저 바꾼다

`-3 % 8`은 `-3`이라 index로 쓸 수 없다. unsigned로 바꾼 뒤 나눈다.

```cpp
// anti-pattern
const int index{key % 8};
```

```cpp
// 좋은 코드
const unsigned int index{
    static_cast<unsigned int>(key) % 8U};
```

## 연습

| 파일 | 만들 것 | 하는 일 |
|---|---|---|
| `exercises/int_vector.cc` | `IntVector` | 동적 array |
| `exercises/linked_list.cc` | `LinkedList` | 넣고 없애기 |
| `exercises/ring_queue.cc` | `RingQueue` | 돌려 쓰는 queue |
| `exercises/hash_set.cc` | `HashSet` | bucket에 나눠 담기 |

class의 선언은 `tests/`의 `.h` 파일에 있다. test는 operation을 차례로 실행하며
standard library의 결과와 비교한다.

```bash
ctest --test-dir build -R 32-data-structures.exercises --output-on-failure
```

## 점검 질문

1. 동적 array의 capacity를 1씩 늘리면 무엇이 문제인가?
2. linked list에서 100번째 값을 읽으려면 node를 몇 번 따라가는가?
3. 음수 key에 `%`를 그대로 쓰면 왜 안 되는가?
