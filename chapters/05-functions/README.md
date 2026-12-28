# 05. 함수

function은 이름을 붙인 code 묶음이다. 한 번 만들고 여러 번 호출한다.

## 모양

```cpp
int Add(int a, int b) {
  return a + b;
}
```

| 부분 | 예 | 뜻 |
|---|---|---|
| return type | `int` | 돌려주는 값의 type. 없으면 `void` |
| 이름 | `Add` | `PascalCase`로 쓴다 |
| parameter | `int a, int b` | 호출할 때 받는 값 |
| `return` | `return a + b;` | 값을 돌려주고 function을 끝낸다 |

`Add(2, 3)`처럼 호출한다. 이때 넘기는 `2`, `3`을 argument라고 한다.

## declaration과 definition

function은 호출하기 **전에** 알려져 있어야 한다.

```cpp
int Add(int a, int b);  // declaration

int Add(int a, int b) {  // definition
  return a + b;
}
```

연습의 `tests/*.h`에 있는 것이 declaration이고, `exercises/*.cc`에 쓰는 것이
definition이다.

## 값은 복사된다

parameter는 argument의 **복사본**이다. function 안에서 바꿔도 호출한 쪽은
그대로다. 원본을 바꾸는 방법은 7장에서 배운다.

## variable의 범위

`{ }` 안에서 만든 variable은 그 안에서만 쓸 수 있다. 다른 function의
`number`는 이름이 같아도 서로 다른 variable이다.

## namespace { }

예제와 답안의 `namespace { }`는 그 안의 function을 이 파일에서만 쓰겠다는
뜻이다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 계산과 출력을 나눈다

안에서 출력하는 function은 결과를 다른 계산에 쓸 수 없고 test하기도 어렵다.

```cpp
// anti-pattern
void Add(int a, int b) {
  std::cout << a + b;
}
```

```cpp
// 좋은 코드
int Add(int a, int b) {
  return a + b;
}
```

### 반복되는 code는 function으로

복사해 붙인 code는 고칠 때 한 곳을 빠뜨리기 쉽다.

```cpp
// anti-pattern
void Menu() {
  std::cout << "-----\n" << "1) 추가\n";
  std::cout << "-----\n" << "2) 삭제\n";
}
```

```cpp
// 좋은 코드
void Item(int n, const char* name) {
  std::cout << "-----\n";
  std::cout << n << ") " << name << '\n';
}
```

## 연습

입력과 출력은 test가 맡는다.

| 파일 | function | 할 일 |
|---|---|---|
| `exercises/max_of_three.cc` | `int MaxOfThree(int a, int b, int c)` | 가장 큰 값. `Max`를 먼저 만든다 |
| `exercises/power.cc` | `int Power(int base, int exponent)` | `base`를 `exponent`번 곱한 값 |
| `exercises/count_primes.cc` | `int CountPrimes(int n)` | 2부터 `n`까지 prime number의 개수 |

`count_primes.cc`는 helper function의 이름과 모양도 직접 정한다. 4장의
`IsPrime`을 떠올려 본다.

```bash
ctest --test-dir build -R 05-functions.exercises --output-on-failure
```

## 점검 질문

1. parameter와 argument는 어떻게 다른가?
2. `AddOne(number)`를 호출해도 `number`가 그대로인 이유는 무엇인가?
3. `void` function은 언제 쓰는가?
