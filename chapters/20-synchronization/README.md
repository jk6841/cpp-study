# 20. 동기화

mutex 말고도 thread끼리 순서를 맞추는 도구가 있다.

## atomic

```cpp
std::atomic<int> count{};
++count;          // 다른 thread가 끼어들 수 없다.
count.load();     // 읽기
```

값 하나만 보호할 때 mutex 대신 쓴다. `compare_exchange_weak(expected, value)`는
지금 값이 `expected`일 때만 `value`로 바꾼다. 실패하면 `expected`에 지금 값이
들어오므로 반복문으로 다시 시도한다.

## latch

```cpp
std::latch done{3};
done.count_down();  // 일을 마친 thread마다
done.wait();        // 0이 될 때까지 기다린다.
```

한 번만 쓸 수 있다.

## semaphore

```cpp
std::counting_semaphore<64> slots{4};  // 자리 4개
slots.acquire();                       // 자리가 날 때까지 기다린다.
slots.release();                       // 자리를 돌려준다.
```

## 연습

`exercises/`만 고친다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/atomic_count.cc` | `CountEven` | atomic으로 세기 |
| `exercises/parallel_max.cc` | `ParallelMax` | compare-exchange |
| `exercises/latch_sum.cc` | `SumOfSquares` | latch로 기다리기 |
| `exercises/run_limited.cc` | `RunLimited` | semaphore로 개수 제한 |

```bash
ctest --test-dir build -R 20-synchronization.exercises --output-on-failure
```

## 점검 질문

1. `atomic`과 `mutex`는 각각 언제 쓰는가?
2. `latch`는 다시 쓸 수 있는가?
3. semaphore의 count가 1이면 무엇과 비슷한가?
