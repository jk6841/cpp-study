# C++20 학습

프로그래밍을 처음 배우는 사람을 위한 과정이다. 언어는 C++20을 쓴다.

## 로드맵

### 1부. 프로그래밍 첫걸음

| 장 | 주제 | 배우는 것 | 완료 |
|---|---|---|---|
| 01 | 첫 프로그램 | compile과 실행, 화면 출력, comment, error message 읽기 | [ ] |
| 02 | Variable과 입력 | integer, floating-point, character, boolean, operator, keyboard 입력, `std::format` | [ ] |
| 03 | 조건문 | 비교, 논리 연산, `if`, `switch` | [ ] |
| 04 | 반복문 | `while`, `for`, `break`, `continue` | [ ] |
| 05 | 함수 | 매개변수, 반환값, 변수의 범위 | [ ] |
| 06 | 여러 값 다루기 | `vector`, `string`, 범위 기반 `for` | [ ] |
| 07 | 참조와 메모리 | 값 복사, 참조, 포인터, 수명 | [ ] |
| 08 | 나만의 타입 | `struct`, `class`, 생성자, 멤버 함수 | [ ] |

### 2부. 자원 관리

| 장 | 주제 | 배우는 것 | 완료 |
|---|---|---|---|
| 09 | 객체의 일생 | 소멸자, RAII, 복사와 이동 | [ ] |
| 10 | 스마트 포인터 | `unique_ptr`, `shared_ptr`, 소유권 | [ ] |
| 11 | 오류 처리 | 예외, `optional`, `variant` | [ ] |

### 3부. 추상화

| 장 | 주제 | 배우는 것 | 완료 |
|---|---|---|---|
| 12 | 다형성 | 상속, 가상 함수 | [ ] |
| 13 | 템플릿 | 함수 템플릿, 클래스 템플릿 | [ ] |
| 14 | 컨셉 (C++20) | `concept`, `requires` | [ ] |
| 15 | 컴파일 타임 계산 | `constexpr`, `consteval` | [ ] |

### 4부. 표준 라이브러리

| 장 | 주제 | 배우는 것 | 완료 |
|---|---|---|---|
| 16 | 알고리즘 | 반복자, 람다, `<algorithm>` | [ ] |
| 17 | 레인지 (C++20) | 뷰, 파이프라인 | [ ] |
| 18 | 유용한 도구들 | `map`, `chrono`, 난수, 파일 | [ ] |

### 5부. 고급 주제

| 장 | 주제 | 배우는 것 | 완료 |
|---|---|---|---|
| 19 | 스레드 | `jthread`, 뮤텍스, 조건 변수 | [ ] |
| 20 | 동기화 | `atomic`, `latch`, `semaphore` | [ ] |
| 21 | 코루틴 (C++20) | `co_await`, `co_yield` | [ ] |
| 22 | 모듈 (C++20) | `import`, `export` | [ ] |

### 6부. 혼자 만들기

| 장 | 주제 | 배우는 것 | 완료 |
|---|---|---|---|
| 23 | 여러 파일로 나누기 | header와 source, `#include`, CMake | [ ] |
| 24 | Debugging | 값 출력, GDB, sanitizer | [ ] |
| 25 | Testing | test 작성, GoogleTest | [ ] |

### 7부. 더 알아두면 좋은 것

| 장 | 주제 | 배우는 것 | 완료 |
|---|---|---|---|
| 26 | enum class | `enum class`, `static_cast`, `using enum` | [ ] |
| 27 | string_view와 span | 복사하지 않고 보기 | [ ] |
| 28 | Container 더 알기 | `set`, `unordered_map`, `priority_queue` | [ ] |
| 29 | Operator overloading | `+`, `==`, `<<`, `<=>` | [ ] |

### 8부. 깊이 보기

| 장 | 주제 | 배우는 것 | 완료 |
|---|---|---|---|
| 30 | Value category | lvalue, rvalue, `std::move`, `std::forward` | [ ] |
| 31 | 성능과 cache | 일의 양, cache, `reserve`, 시간 재기 | [ ] |
| 32 | 자료구조 직접 만들기 | 동적 array, linked list, ring queue, hash set | [ ] |

### 작은 프로젝트

빈 file에서 프로그램을 처음부터 만든다. 시작하는 방법은 [projects/README.md](projects/README.md)에 있다.

| 시점 | 프로젝트 |
|---|---|
| 04장 뒤 | [숫자 맞히기 게임](projects/guessing-game/README.md) |
| 08장 뒤 | [할 일 관리 프로그램](projects/todo-list/README.md) |
| 18장 뒤 | [가계부 (파일 저장)](projects/ledger/README.md) |
| 22장 뒤 | [스레드 풀](projects/thread-pool/README.md) |

## 한 장을 공부하는 순서

1. 장의 `README.md`를 읽는다.
2. `examples/`의 코드를 읽고, 결과를 예상한 뒤 실행한다. 고쳐 보고 일부러 틀려 본다.
3. `exercises/`의 `TODO`를 채워 테스트를 통과시킨다. 3장부터는 function을 작성한다.
4. `solutions/`와 비교한다.
5. 점검 질문에 답하고 위 표에 완료 표시를 한다.

## code style

[Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html)를 따른다. 학습용 예외는 `AGENTS.md`에 있다. 아래 명령으로 code를 자동 정리한다 (`clang-format` 필요).

```bash
git ls-files '*.cc' '*.h' | xargs clang-format -i
```

## 빌드와 실행

터미널에서 이 폴더로 이동해 아래 명령을 차례로 실행한다. C++20 컴파일러(GCC 13+, Clang 17+, 최신 MSVC)와 CMake 3.20+가 필요하다.

처음 한 번만 설정:

```bash
cmake -S . -B build
```

코드를 고칠 때마다 빌드:

```bash
cmake --build build
```

프로그램 하나 실행 (Visual Studio 빌드는 경로에 `Debug` 폴더가 더 있다):

```bash
./build/01-first-program.examples.hello
```

연습 문제 채점 (풀기 전에는 실패하는 것이 정상):

```bash
ctest --test-dir build -L exercises --output-on-failure
```

입력을 받는 프로그램은 실행한 뒤 값을 입력하고 Enter를 누른다. 테스트는 같은 이름의 `.input` 파일을 입력으로 넣어 준다.

모범 답안까지 빌드하려면 설정할 때 `-DSTUDY_SOLUTIONS=ON`을 준다.
