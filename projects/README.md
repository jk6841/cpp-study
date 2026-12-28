# 작은 프로젝트

장의 연습은 function 하나를 채운다. 여기서는 빈 file에서 프로그램 하나를 처음부터 끝까지 만든다.

| 시점 | 프로젝트 | 주로 쓰는 것 |
|---|---|---|
| 04장 뒤 | [숫자 맞히기 게임](guessing-game/README.md) | 입력, `if`, 반복문 |
| 08장 뒤 | [할 일 관리 프로그램](todo-list/README.md) | function, `vector`, `string`, `class` |
| 18장 뒤 | [가계부](ledger/README.md) | file, `map`, `chrono`, `optional` |
| 22장 뒤 | [스레드 풀](thread-pool/README.md) | `jthread`, mutex, `condition_variable` |

## 만드는 방법

1. 프로젝트 폴더에 `main.cc`를 만든다.
2. 안내의 단계를 **하나씩** 만들고, 단계마다 build해서 실행한다.
3. file이 길어지면 23장처럼 `.h`와 `.cc`로 나눈다. 같은 폴더의 `.cc`는 모두 한 프로그램이 된다.

`main.cc`를 만든 뒤 repository 맨 위 폴더에서 실행한다.

```bash
cmake -S . -B build
```

```bash
cmake --build build
```

```bash
./build/project.guessing-game
```

`guessing-game` 자리에는 만든 프로젝트의 폴더 이름을 쓴다. Visual Studio로 build하면 경로에 `Debug` 폴더가 더 있다.

모범 답안은 없다. 각 안내의 **확인하기**를 직접 해 보고 모두 맞으면 완성이다.
