# 07. 참조와 메모리

## 복사와 reference

```cpp
int count{10};
int copy{count};    // 값을 복사한 새 variable
int& alias{count};  // count의 다른 이름 (reference)
```

`alias`를 바꾸면 `count`가 바뀐다. reference는 만들 때 반드시 대상을 정하고,
나중에 다른 대상으로 바꿀 수 없다.

## reference parameter

| parameter | 뜻 |
|---|---|
| `int number` | 복사본을 받는다 |
| `int& number` | 원본을 받아 바꿀 수 있다 |
| `const std::string& text` | 원본을 받지만 읽기만 한다 |

range-based `for`에서도 `int& score : scores`로 쓰면 원본이 바뀐다.

## pointer

값이 있는 곳의 **주소**를 담는다.

```cpp
int score{90};
int* pointer{&score};  // &: 주소를 얻는다
*pointer = 100;        // *: 가리키는 값을 읽고 쓴다
pointer = nullptr;     // 가리키는 것이 없다
```

`nullptr`에 `*`를 하면 안 된다. 쓰기 전에 확인한다.

## 수명

function 안에서 만든 variable은 function이 끝나면 사라진다. 사라진 값을
가리키는 reference나 pointer를 돌려주면 안 된다.

```cpp
int& Broken() {
  int local{1};
  return local;  // 잘못: local은 여기서 사라진다.
}
```

`vector`에 `push_back`하면 안의 값이 다른 곳으로 옮겨질 수 있다. 그 전에 얻은
pointer는 더 쓰지 않는다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 지역 variable의 reference 반환

지역 variable은 function이 끝날 때 사라진다. 값으로 돌려주면 안전하다.

```cpp
// anti-pattern
int& Twice(int n) {
  int result{n * 2};
  return result;
}
```

```cpp
// 좋은 코드
int Twice(int n) {
  return n * 2;
}
```

### 없을 수 없으면 reference

반드시 대상이 있어야 하는 parameter를 pointer로 받으면, `nullptr`이 들어올 수 있다.

```cpp
// anti-pattern
void Reset(int* score) {
  *score = 0;  // nullptr이면?
}
```

```cpp
// 좋은 코드
void Reset(int& score) {
  score = 0;
}
```

## 연습

| 파일 | function | 할 일 |
|---|---|---|
| `exercises/swap.cc` | `Swap(a, b)` | 두 값을 바꾼다 |
| `exercises/add_bonus.cc` | `AddBonus(scores, bonus)` | 모두 더한다. 최대 100 |
| `exercises/find_value.cc` | `FindValue(numbers, target)` | 처음 나온 원소의 pointer. 없으면 `nullptr` |
| `exercises/replace_char.cc` | `ReplaceChar(text, from, to)` | 모두 바꾸고 개수를 돌려준다 |

```bash
ctest --test-dir build -R 07-references.exercises --output-on-failure
```

## 점검 질문

1. `int copy{count};`와 `int& alias{count};`는 어떻게 다른가?
2. `AddBonus`에서 `for (int score : scores)`로 쓰면 어떻게 되는가?
3. function 안의 variable의 reference를 돌려주면 왜 안 되는가?
