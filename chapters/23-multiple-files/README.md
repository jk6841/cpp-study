# 23. 여러 파일로 나누기

지금까지는 program 하나를 파일 하나에 썼다. code가 길어지면 header(`.h`)와
source(`.cc`)로 나눈다.

## declaration과 definition

```cpp
int Twice(int value);                             // declaration
int Twice(int value) { return value * 2; }        // definition
```

compiler는 호출하는 곳에서 declaration만 알면 된다. definition은 program 전체에
한 번만 있어야 한다.

## header와 source

`greeting.h`에는 declaration을 쓴다.

```cpp
#ifndef GREETING_H_
#define GREETING_H_

#include <string>

std::string Greeting(const std::string& name);

#endif  // GREETING_H_
```

`greeting.cc`에는 definition을 쓰고, 쓰는 쪽은 `#include "greeting.h"`를 한다.
`#ifndef` 세 줄은 header guard다. 같은 header가 두 번 들어와도 내용은 한 번만 남는다.

class는 header에 선언하고, member function은 `.cc`에 `Rectangle::Area`처럼 쓴다.
한 `.cc` 안에서만 쓰는 function은 unnamed namespace에 둔다.

```cpp
namespace {
bool IsVowel(char c);
}  // namespace
```

## error 두 가지

| message | 뜻 | 확인할 것 |
|---|---|---|
| `was not declared` | declaration을 못 봤다 | `#include` |
| `undefined reference` | definition이 없다 | build에 `.cc`가 들어갔는가 |

## CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.20)
project(greeting LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(greeting main.cc greeting.cc)
```

`examples/project/`를 build하고 실행한다. repository의 첫 폴더에서 입력한다.

```bash
cmake -S chapters/23-multiple-files/examples/project -B build/project
```

```bash
cmake --build build/project
```

```bash
./build/project/greeting
```

`greeting.cc`를 `add_executable`에서 빼고 다시 build해 error를 읽어 본다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### header에 definition을 두지 않는다

header는 include한 곳마다 복사된다. definition은 `.cc` 하나에만 둔다.

```cpp
// anti-pattern
// math.h
int Twice(int n) { return n * 2; }
```

```cpp
// 좋은 코드
// math.h
int Twice(int n);
// math.cc에 definition
```

### header에 using namespace 금지

header의 `using namespace`는 include하는 쪽이 모르는 사이에 이름 충돌을 만든다.

```cpp
// anti-pattern
using namespace std;
string Greeting();
```

```cpp
// 좋은 코드
std::string Greeting();
```

## 연습

`exercises/`의 폴더 하나가 문제 하나다. header는 읽고, `.cc`를 완성한다.

| 폴더 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/temperature` | `ToFahrenheit`, `IsFreezing` | namespace 안의 function |
| `exercises/rectangle` | `Rectangle` | member function의 definition |
| `exercises/vowels` | `CountVowels` | 숨긴 function 만들어 쓰기 |
| `exercises/order` | `Subtotal`, `Total` | source 두 개가 함께 동작 |

```bash
ctest --test-dir build -R 23-multiple-files.exercises --output-on-failure
```

## 점검 질문

1. header에 function의 definition을 쓰고 두 `.cc`에서 include하면 어떻게 되는가?
2. header guard는 무엇을 막는가?
3. `undefined reference`는 compile과 link 중 어느 단계에서 나는가?
