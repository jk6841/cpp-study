# 22. 모듈

`#include`는 파일의 글자를 그대로 붙여 넣는다. module은 내보낸 이름만 가져온다.

## export와 import

```cpp
// greeting.cc (module interface)
export module greeting;

int Secret() { return 41; }  // module 안에서만 보인다.

export int Answer() { return Secret() + 1; }
```

```cpp
// main.cc
#include <iostream>

import greeting;

int main() { std::cout << Answer(); }
```

`export namespace`를 쓰면 namespace 안의 이름을 모두 내보낸다. header guard가 필요
없고, 같은 내용을 여러 번 compile하지 않는다.

## build

module은 **interface를 먼저** compile해야 한다. 이 장은 GCC 13 기준이고, GCC에서는
`-fmodules-ts`가 필요하다.

```bash
cd chapters/22-modules/examples/hello
g++ -std=c++20 -fmodules-ts greeting.cc main.cc -o hello
./hello
```

GCC 13의 module 지원은 아직 완전하지 않다. 표준 header는 `import`보다 먼저
`#include`하고, 이 연습의 module은 `int` 같은 기본 type만 주고받는다. Clang과 MSVC는
option이 달라서 이 장의 test는 GCC에서만 실행된다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 필요한 것만 export

모두 내보내면 쓰는 쪽이 내부 function에 의존해 고치기 어려워진다.

```cpp
// anti-pattern
export int Helper();
export int Total();
export int Answer();
```

```cpp
// 좋은 코드
int Helper();
int Total();
export int Answer();
```

### 표준 header는 import 앞에

이 장에서 쓰는 GCC 13은 `import` 뒤의 `#include`에서 error가 날 수 있다.

```cpp
// anti-pattern
import greeting;

#include <iostream>
```

```cpp
// 좋은 코드
#include <iostream>

import greeting;
```

## 연습

`exercises/<이름>/<이름>.cc`를 고친다. `export`를 붙이지 않으면 test가 compile되지
않는다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/clamp/clamp.cc` | `Clamp` | 범위 안으로 맞추기 |
| `exercises/rectangle/rectangle.cc` | `AreaPlusPerimeter` | struct export |
| `exercises/temperature/temperature.cc` | `ToFahrenheit` | namespace export |
| `exercises/digit_sum/digit_sum.cc` | `DigitSum` | 숨긴 function 쓰기 |

```bash
ctest --test-dir build -R 22-modules.exercises --output-on-failure
```

## 점검 질문

1. `#include`와 `import`는 무엇이 다른가?
2. `export`하지 않은 function을 밖에서 부르면 어떻게 되는가?
3. module interface를 먼저 compile해야 하는 이유는 무엇인가?
