# AGENTS.md

## 용어 표기

설명은 한국어로 쓰되, **전문 용어는 영어를 그대로 쓴다.** 번역하거나 한글로 음차하지 않는다.
README, slide, 코드 comment, 대화 답변에 모두 적용한다.

| 쓴다 | 쓰지 않는다 |
|---|---|
| build, compile, compiler | 빌드, 컴파일, 컴파일러 |
| variable, type | 변수, 타입 |
| integer, floating-point | 정수, 실수 |
| character, string | 문자, 문자열 |
| initialization | 초기화 |
| comment, error, newline | 주석, 오류, 줄바꿈 |
| statement, operator | 문장, 연산자 |

- `실행`, `입력`, `출력`, `값`처럼 일상적으로 쓰는 말은 한국어로 둔다.
- 프로그램이 출력하는 string은 바꾸지 않는다. `.expected` 파일과 비교해서 채점한다.

## C++ coding style

C++ code는 [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html)를 따른다.
`.cc`, `.h` 파일뿐 아니라 README와 slide 안의 code에도 적용한다.
아래는 자주 쓰는 규칙만 뽑은 것이다. 여기에 없는 내용은 가이드 원문을 따른다.

- C++20을 쓰고, C++23 기능과 non-standard extension은 쓰지 않는다.
- indent는 space 2칸, 한 줄은 80자 이내.
- type과 function 이름은 `PascalCase`, variable 이름은 `snake_case`.
- class data member는 `snake_case_`처럼 뒤에 `_`를 붙인다.
- 프로그램 내내 값이 고정된 `constexpr`/`const`와 enumerator는 `kPascalCase`.
  함수 안의 지역 `const` variable은 `snake_case`도 된다.
- namespace 이름은 `snake_case`.
- C++ 파일 확장자는 `.cc`, header는 `.h`.
- header guard는 `#pragma once` 대신 `#define` guard를 쓴다.
- exception, C++20 modules, coroutines, range views(`std::views`, `|`)는 쓰지 않는다.
  아래 예외는 제외한다.

### 학습용 예외

가이드와 다르지만 이 repository에서는 허용한다.

| 항목 | 허용 범위 | 이유 |
|---|---|---|
| exception | 11장 | 언어 기능을 배워야 한다 |
| range views, `\|` | 17장 | C++20의 주요 기능이다 |
| coroutine type 직접 작성 | 21장 | 동작 원리를 배운다 |
| C++20 modules | 22장 | C++20의 주요 기능이다 |
| 한글 comment와 출력 string | 전체 | 한국어 학습 자료다 (UTF-8) |

### Formatting

C++ code는 `.clang-format`(Google style)으로 정리한 뒤 commit한다.

```bash
git ls-files '*.cc' '*.h' | xargs clang-format -i
```
