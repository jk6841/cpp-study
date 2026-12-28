# 01. 첫 프로그램

## 프로그램이 실행되기까지

1. **작성:** 사람이 읽을 수 있는 source code를 `.cc` 파일에 쓴다.
2. **Compile:** compiler가 source code를 컴퓨터가 실행할 수 있는 파일로 바꾼다.
3. **실행:** 만들어진 파일을 실행한다.

코드를 고치면 다시 compile해야 결과가 바뀐다.

## 코드의 뼈대

```cpp
#include <iostream>  // 입출력 library를 가져온다

int main() {              // 프로그램은 여기서 시작한다
  std::cout << "안녕\n";  // 화면에 출력한다
}
```

- Statement는 `;`로 끝난다.
- `"..."`는 string(글자 묶음)이고, `\n`은 newline이다.
- `//` 뒤는 comment다. Compiler는 무시한다.

## Error가 나면

가장 **처음** 나온 error부터 본다. `파일이름:줄:칸: error: 설명` 형식이다.
`hello.cc`에서 `;` 하나를 지우고 build해 직접 확인해 보자.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 한 줄에 statement 하나

한 줄에 몰아 쓰면 읽기 어렵고, error message의 줄 번호만으로 어느 statement인지 알 수 없다.

```cpp
// anti-pattern
std::cout << "A\n"; std::cout << "B\n";
```

```cpp
// 좋은 코드
std::cout << "A\n";
std::cout << "B\n";
```

### comment에는 이유를 쓴다

code를 읽으면 아는 내용을 다시 쓰면, code를 고칠 때 comment만 틀린 채 남는다. 왜 그렇게 했는지를 쓴다.

```cpp
// anti-pattern
// "합계: "를 출력한다
std::cout << "합계: ";
```

```cpp
// 좋은 코드
// 다음 줄에 값을 이어 쓰므로 newline이 없다
std::cout << "합계: ";
```

## 연습

`exercises/introduce.cc`를 고쳐서 `exercises/introduce.expected`와 똑같이 출력한다.

## 점검 질문

1. Compile은 무엇을 하는 일인가?
2. `\n`을 빼면 출력이 어떻게 달라지는가?
3. `std::cout << 1 + 2;`와 `std::cout << "1 + 2";`의 출력은 왜 다른가?
