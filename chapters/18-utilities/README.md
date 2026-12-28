# 18. 유용한 도구들

## std::map

key로 값을 찾는다. key 순서로 정렬되어 있다.

```cpp
std::map<std::string, int> ages;
ages["민수"] = 20;          // 넣기
++ages["지영"];             // 없으면 0에서 시작
ages.contains("민수");      // 있는지 확인
```

`ages["없는 key"]`는 읽기만 해도 원소가 생긴다.

## chrono

```cpp
const std::chrono::sys_days day{std::chrono::year{2026} /
                                std::chrono::January / 1};
const auto start{std::chrono::steady_clock::now()};  // 시간 재기
```

## 난수

```cpp
std::mt19937 engine{42};
std::uniform_int_distribution<int> die{1, 6};
die(engine);
```

`engine`은 난수를 만들고, `distribution`은 원하는 범위로 바꾼다.

## 파일

```cpp
std::ofstream out{"a.txt"};  // 쓰기
std::ifstream in{"a.txt"};   // 읽기. 열지 못하면 !in이 true
```

객체가 사라질 때 파일이 닫힌다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 읽을 때 []를 쓰지 않는다

`map[key]`는 key가 없으면 만든다. 확인할 때는 `contains`나 `find`를 쓴다.

```cpp
// anti-pattern
if (ages["kim"] > 0) {
}  // "kim"이 생긴다
```

```cpp
// 좋은 코드
if (ages.contains("kim")) {
}
```

### file이 열렸는지 확인한다

file을 열지 못해도 program은 계속 돈다. 확인하지 않으면 빈 결과를 정상으로 여긴다.

```cpp
// anti-pattern
std::ifstream in{"a.txt"};
in >> value;
```

```cpp
// 좋은 코드
std::ifstream in{"a.txt"};
if (!in) {
  std::cerr << "열 수 없음\n";
}
```

## 연습

`exercises/`만 고친다.

| 파일 | 만들 것 | 할 일 |
|---|---|---|
| `exercises/word_count.cc` | `WordCount` | 단어별 횟수 |
| `exercises/days_between.cc` | `DaysBetween` | 날짜 사이의 날 수 |
| `exercises/roll_dice.cc` | `RollDice` | 주사위 굴리기 |
| `exercises/sum_file.cc` | `SumFile` | 파일의 수 더하기 |

```bash
ctest --test-dir build -R 18-utilities.exercises --output-on-failure
```

## 점검 질문

1. `map`에서 없는 key를 `[]`로 읽으면 어떻게 되는가?
2. seed가 같으면 난수는 어떻게 되는가?
3. 파일은 언제 닫히는가?
