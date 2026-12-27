# C++20 학습

처음부터 C++20 방식으로 배운다. 옛 방식은 기존 코드를 읽는 데 필요한 만큼만 짚는다.

## 로드맵

### 1부. 기초

| 장 | 주제 | 핵심 내용 | C++20 | 완료 |
|---|---|---|---|---|
| 01 | 기본 문법 | 타입, 초기화, `auto`, 제어문, `const` | 지정 초기화, `<=>` 맛보기 | [ ] |
| 02 | 함수와 참조 | 값/참조 전달, 오버로딩, 포인터, 수명 | `std::span` | [ ] |
| 03 | 문자열과 컨테이너 | `string`, `string_view`, `vector`, `array`, `map` | `std::format`, `starts_with`, `contains` | [ ] |
| 04 | 클래스 | 생성자, 불변식, `const` 멤버, 연산자 오버로딩 | 기본 비교 연산자 | [ ] |

### 2부. 자원 관리

| 장 | 주제 | 핵심 내용 | C++20 | 완료 |
|---|---|---|---|---|
| 05 | RAII와 수명 | 소멸자, 복사, 이동, Rule of 0/5 | | [ ] |
| 06 | 스마트 포인터 | `unique_ptr`, `shared_ptr`, `weak_ptr`, 소유권 | `make_unique_for_overwrite` | [ ] |
| 07 | 오류 처리 | 예외, 예외 안전성, `optional`, `variant` | `std::source_location` | [ ] |

### 3부. 추상화

| 장 | 주제 | 핵심 내용 | C++20 | 완료 |
|---|---|---|---|---|
| 08 | 다형성 | 상속, 가상 함수, 합성, `std::visit` | | [ ] |
| 09 | 템플릿 | 함수/클래스 템플릿, 특수화, 가변 인자 | 축약 함수 템플릿 | [ ] |
| 10 | 컨셉 | 제약, `requires` | Concepts | [ ] |
| 11 | 컴파일 타임 | `constexpr`, `if constexpr`, 타입 특성 | `consteval`, `constinit` | [ ] |

### 4부. 표준 라이브러리

| 장 | 주제 | 핵심 내용 | C++20 | 완료 |
|---|---|---|---|---|
| 12 | 반복자와 알고리즘 | 반복자 범주, `<algorithm>`, 람다 | 제약된 알고리즘 | [ ] |
| 13 | 레인지 | 뷰, 파이프라인, 지연 평가 | Ranges | [ ] |
| 14 | 시간과 유틸리티 | `chrono`, 난수, 비트 연산, 파일 | 달력, `<bit>`, `<numbers>` | [ ] |

### 5부. 동시성과 고급 주제

| 장 | 주제 | 핵심 내용 | C++20 | 완료 |
|---|---|---|---|---|
| 15 | 스레드 | 뮤텍스, 조건 변수, `future` | `jthread`, `stop_token` | [ ] |
| 16 | 동기화와 원자성 | `atomic`, 메모리 모델 | `latch`, `barrier`, `semaphore` | [ ] |
| 17 | 코루틴 | `co_await`, `co_yield`, promise 타입 | Coroutines | [ ] |
| 18 | 모듈 | `import`, `export`, 헤더와 비교 | Modules | [ ] |

### 마무리 프로젝트

1. 명령행 할 일 관리기 (1~2부)
2. 제네릭 LRU 캐시 (3~4부)
3. `jthread` 기반 스레드 풀 (5부)

## 한 장을 공부하는 순서

1. 장의 `README.md`에서 목표를 읽는다.
2. `examples/`를 읽고, 결과를 예상한 뒤 실행한다. 고쳐 보고 일부러 깨 본다.
3. `exercises/`의 `TODO`를 채워 테스트를 통과시킨다.
4. `solutions/`와 비교한다.
5. 점검 질문에 답하고 위 표에 완료 표시를 한다.

## 빌드와 실행

C++20 컴파일러(GCC 13+, Clang 17+, 최신 MSVC)와 CMake 3.20+가 필요하다.

```bash
cmake -S . -B build
```

```bash
cmake --build build
```

```bash
ctest --test-dir build -L examples --output-on-failure
```

연습 문제만 검사 (풀기 전에는 실패하는 것이 정상):

```bash
ctest --test-dir build -L exercises --output-on-failure
```

모범 답안까지 빌드하려면 설정할 때 `-DSTUDY_SOLUTIONS=ON`을 준다.

18장(모듈)은 별도 빌드 설정(CMake 3.28+, Ninja)이 필요하므로 그 장에서 추가한다.
