# 할 일 관리 프로그램 (08장 뒤)

menu를 골라 할 일을 추가하고, 보고, 완료하고, 지운다. 프로그램을 끝내면 내용은 사라진다. file 저장은 가계부에서 한다.

```text
1) 추가  2) 목록  3) 완료  4) 삭제  0) 끝
선택: 1
할 일: 우유 사기
선택: 2
1. [ ] 우유 사기
```

## 설계

입력과 출력은 `main`에서 하고, 할 일을 다루는 code는 `class`에 둔다. 그러면 연습처럼 값만 넣고 결과를 확인할 수 있다.

```cpp
struct Task {
  std::string title;
  bool done{false};
};

class TodoList {
 public:
  void Add(const std::string& title);
  bool Complete(int number);  // 없는 번호면 false
  bool Remove(int number);    // 없는 번호면 false
  const std::vector<Task>& Tasks() const;

 private:
  std::vector<Task> tasks_;
};
```

번호는 화면처럼 1부터 시작한다.

## 단계

1. `Task`와 `Add`, `Tasks`를 만들고 `main`에서 두 개를 넣어 출력한다.
2. menu를 반복하고 `0`을 고르면 끝낸다.
3. 추가와 목록을 menu에 연결한다.
4. `Complete`와 `Remove`를 만든다.
5. 빈 제목, 없는 번호, 숫자가 아닌 입력을 처리한다.

## 가져다 쓰는 code

`std::cin >> title`은 띄어쓰기에서 멈춘다. 한 줄 전체는 `std::getline`으로 읽는다.

```cpp
std::string title;
std::getline(std::cin, title);
```

`>>`로 숫자를 읽은 뒤에는 newline이 남아 있다. `getline` 전에 버린다.

```cpp
#include <limits>

std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
```

숫자가 아닌 입력은 [숫자 맞히기 게임](../guessing-game/README.md)의 방법으로 처리한다.

## 확인하기

- [ ] `우유 사기`처럼 띄어쓰기가 있는 제목이 그대로 저장된다.
- [ ] 목록이 비어 있으면 "할 일이 없어요"처럼 알려 준다.
- [ ] `0`번, `-1`번, 개수보다 큰 번호를 완료하거나 지워도 죽지 않는다.
- [ ] 1번을 지우면 2번이 1번이 된다.
- [ ] 숫자 자리에 글자를 입력해도 menu가 무한히 반복되지 않는다.

## 더 해 보기

- 남은 할 일만 보는 menu를 만든다.
- 제목을 고치는 menu를 만든다.
