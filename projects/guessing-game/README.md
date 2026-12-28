# 숫자 맞히기 게임 (04장 뒤)

컴퓨터가 1부터 100 사이의 integer 하나를 고르고, 사용자가 맞힌다.

```text
숫자를 입력하세요: 50
더 작아요.
숫자를 입력하세요: 25
더 커요.
숫자를 입력하세요: 37
정답! 3번 만에 맞혔어요.
```

## 단계

1. 정답을 `42`로 정해 두고, 한 번 입력받아 큰지 작은지 출력한다.
2. 맞힐 때까지 반복한다.
3. 몇 번 만에 맞혔는지 센다.
4. 정답을 매번 다르게 고른다.
5. 숫자가 아닌 입력과 범위 밖의 값을 걸러 낸다. 이런 입력은 횟수에 넣지 않는다.
6. 끝나면 다시 할지 묻는다.

## 가져다 쓰는 code

아직 배우지 않은 내용이다. 지금은 그대로 가져다 쓴다.

4단계의 난수는 18장에서 배운다.

```cpp
#include <random>

std::random_device device;
std::mt19937 engine{device()};
std::uniform_int_distribution<int> distribution{1, 100};
const int answer{distribution(engine)};
```

5단계에서 숫자가 아닌 것을 입력하면 `std::cin`이 실패한 상태로 남는다. 상태를 지우고 그 줄을 버려야 다시 입력받을 수 있다.

```cpp
#include <limits>

int guess{0};
if (!(std::cin >> guess)) {
  if (std::cin.eof()) {
    return 0;  // 입력이 끝났다.
  }
  std::cin.clear();
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  std::cout << "숫자를 입력하세요.\n";
  continue;  // 반복문 안에서 쓴다.
}
```

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 범위의 값에 이름을 붙인다

`1`과 `100`을 여러 곳에 적으면 범위를 바꿀 때 한 곳을 빠뜨린다.

```cpp
// anti-pattern
if (guess < 1 || guess > 100) {
}
```

```cpp
// 좋은 코드
const int low{1};
const int high{100};
if (guess < low || guess > high) {
}
```

### 실패한 입력을 그대로 두지 않는다

실패한 `std::cin`은 계속 실패 상태라서 반복문이 끝나지 않는다.

```cpp
// anti-pattern
while (guess != answer) {
  std::cin >> guess;
}
```

```cpp
// 좋은 코드
while (guess != answer) {
  if (!(std::cin >> guess)) {
    break;  // 또는 clear()와 ignore()
  }
}
```

## 확인하기

- [ ] 처음에 바로 맞히면 1번으로 나온다.
- [ ] `abc`를 입력해도 끝나지 않고 다시 묻는다.
- [ ] `0`이나 `101`은 횟수에 들어가지 않는다.
- [ ] 실행할 때마다 정답이 다르다.
- [ ] 다시 하면 횟수가 0부터 시작한다.

## 더 해 보기

- 기회를 7번으로 제한한다. 왜 7번이면 항상 맞힐 수 있는지 생각해 본다.
- 거꾸로, 사용자가 고른 숫자를 컴퓨터가 맞히게 한다.
