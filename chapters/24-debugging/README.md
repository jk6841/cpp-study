# 24. Debugging

program이 예상과 다르게 동작할 때 원인을 찾는 방법이다.

## 순서

1. 틀리는 입력을 가장 작게 만든다.
2. 어디까지 맞는지 확인한다.
3. 한 번에 한 곳만 고치고 다시 실행한다.

## 값 출력하기

```cpp
std::cerr << "count=" << count << '\n';
```

`std::cerr`는 결과를 내보내는 `std::cout`과 따로라서 확인용으로 쓴다
(`examples/trace.cc`).

## debugger (GDB)

debugger는 program을 멈추고 값을 들여다본다. debug 정보를 넣어 따로 build한다.
sanitizer의 leak 검사는 debugger 아래에서 동작하지 않아 함께 끈다.

```bash
cmake -S . -B build/debug -DCMAKE_BUILD_TYPE=Debug -DSTUDY_SANITIZE=OFF
```

```bash
cmake --build build/debug --target 24-debugging.examples.step
```

```bash
gdb ./build/debug/24-debugging.examples.step
```

| GDB 명령 | 하는 일 |
|---|---|
| `break SumScores` | function에 breakpoint를 둔다 |
| `run` | 실행해서 breakpoint에서 멈춘다 |
| `next` | 한 줄 실행한다 |
| `step` | 호출하는 function 안으로 들어간다 |
| `print total` | 값을 본다 |
| `backtrace` | 여기까지 어떻게 불렸는지 본다 |
| `continue` | 다음 breakpoint까지 실행한다 |
| `quit` | 끝낸다 |

macOS의 기본 debugger는 LLDB라서 명령이 조금 다르다. Visual Studio나 VS Code에서는
줄 번호 옆을 눌러 breakpoint를 둔다.

## Sanitizer

이 repository는 AddressSanitizer와 UBSan을 기본으로 켠다. 범위 밖 읽기 같은 실수를
실행 중에 알려 준다.

```bash
./build/24-debugging.examples.sanitizer crash
```

report의 `ERROR:` 줄에서 종류를 보고, 그 아래에서 내 파일 이름이 처음 나오는 줄을
찾는다. (MSVC에서는 이 설정이 켜지지 않는다.)

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 확인용 출력은 cerr

`std::cout`에 섞어 쓰면 program의 결과가 달라진다.

```cpp
// anti-pattern
std::cout << "여기 " << i << '\n';
```

```cpp
// 좋은 코드
std::cerr << "i=" << i << '\n';
```

### 조용히 넘기지 않는다

문제를 임시로 피하면 더 먼 곳에서 틀린 결과가 나온다. 계약에 어긋나면 `assert`로 멈춘다.

```cpp
// anti-pattern
int Average(int sum, int n) {
  if (n == 0) n = 1;  // 숨긴다
  return sum / n;
}
```

```cpp
// 좋은 코드
int Average(int sum, int n) {
  assert(n > 0);
  return sum / n;
}
```

## 연습

`exercises/`의 code에는 bug가 하나씩 있다. 고쳐서 test를 통과시킨다.

| 파일 | function | 해야 할 동작 |
|---|---|---|
| `exercises/average.cc` | `Average` | 평균 |
| `exercises/largest.cc` | `Largest` | 가장 큰 값 |
| `exercises/sum_range.cc` | `SumRange` | `first`부터 `last`까지의 합 |
| `exercises/reversed.cc` | `Reversed` | 순서 뒤집기 |

```bash
ctest --test-dir build -R 24-debugging.exercises --output-on-failure
```

## 점검 질문

1. breakpoint는 무엇을 하는가?
2. `next`와 `step`은 무엇이 다른가?
3. test가 모두 통과하면 bug가 없다고 할 수 있는가?
