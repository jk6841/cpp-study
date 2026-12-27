# 01. 첫 프로그램

## 프로그램이 실행되기까지

1. **작성:** 사람이 읽을 수 있는 source code를 `.cpp` 파일에 쓴다.
2. **Compile:** compiler가 source code를 컴퓨터가 실행할 수 있는 파일로 바꾼다.
3. **실행:** 만들어진 파일을 실행한다.

코드를 고치면 다시 compile해야 결과가 바뀐다.

## 코드의 뼈대

```cpp
#include <iostream>              // 입출력 library를 가져온다

int main() {                     // 프로그램은 여기서 시작한다
    std::cout << "안녕\n";       // 화면에 출력한다
}
```

- Statement는 `;`로 끝난다.
- `"..."`는 string(글자 묶음)이고, `\n`은 newline이다.
- `//` 뒤는 comment다. Compiler는 무시한다.

## Error가 나면

가장 **처음** 나온 error부터 본다. `파일이름:줄:칸: error: 설명` 형식이다.
`hello.cpp`에서 `;` 하나를 지우고 build해 직접 확인해 보자.

## 연습

`exercises/introduce.cpp`를 고쳐서 `exercises/introduce.expected`와 똑같이 출력한다.

## 점검 질문

1. Compile은 무엇을 하는 일인가?
2. `\n`을 빼면 출력이 어떻게 달라지는가?
3. `std::cout << 1 + 2;`와 `std::cout << "1 + 2";`의 출력은 왜 다른가?
