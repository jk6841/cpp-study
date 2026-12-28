# 가계부 (18장 뒤)

수입과 지출을 기록하고 file에 저장한다. 다시 실행하면 이어서 쓴다.

```text
1) 추가  2) 목록  3) 월별 합계  4) 분류별 합계  0) 끝
선택: 3
2026-01: 수입 2000000, 지출 53000
```

## 설계

```cpp
struct Entry {
  std::chrono::year_month_day date;
  std::int64_t amount{0};  // 수입은 양수, 지출은 음수
  std::string category;    // 띄어쓰기 없음
  std::string memo;
};
```

금액은 `double`이 아니라 integer로 다룬다. floating-point는 작은 오차가 생긴다.

저장 file은 한 줄에 항목 하나다. 순서는 날짜, 금액, 분류, memo다. memo는 띄어쓰기가 있을 수 있으므로 마지막에 둔다.

```text
2026-01-05 -3000 식비 학교 앞 김밥
2026-01-25 2000000 월급 1월분
```

읽고 쓰는 function은 stream을 받게 만든다. file 대신 `std::istringstream`을 넣어 확인하기 쉽다.

```cpp
std::optional<Entry> ParseLine(const std::string& line);  // 잘못된 줄이면 nullopt
std::vector<Entry> Load(std::istream& in);
void Save(std::ostream& out, const std::vector<Entry>& entries);
```

## 단계

1. 항목을 `vector`에 추가하고 목록을 출력한다.
2. `Save`를 만들고 `std::ofstream`으로 저장한다.
3. `ParseLine`과 `Load`를 만들고, 시작할 때 file을 읽는다. file이 없으면 빈 가계부로 시작한다.
4. 월별 합계를 구한다. `std::map`을 쓰면 달 순서로 나온다.
5. 분류별 지출 합계를 구한다.
6. 없는 날짜와 잘못된 줄을 처리한다.

## 힌트

- `std::getline(in, line)`으로 한 줄을 읽고, `<sstream>`의 `std::istringstream`에 넣어 `>>`로 나눈다.
- 날짜의 `-`는 `char` variable로 읽어 버린다.
- `2026-02-30` 같은 날짜는 `date.ok()`가 `false`다.
- `std::stoi`는 실패하면 exception을 던진다. 이 과정에서는 `>>`의 성공 여부를 확인한다.

## 좋은 코드와 anti-pattern

anti-pattern은 당장은 동작해 보여도 문제를 만들기 쉬운 방식이다.

### 돈은 integer로

floating-point는 `0.1 + 0.2`가 정확히 `0.3`이 아니다.

```cpp
// anti-pattern
double total{0.0};
```

```cpp
// 좋은 코드
std::int64_t total{0};
```

### 읽기에 성공했는지 확인한다

잘못된 줄을 읽으면 엉뚱한 값이 저장된다.

```cpp
// anti-pattern
in >> amount;
entries.push_back(amount);
```

```cpp
// 좋은 코드
if (in >> amount) {
  entries.push_back(amount);
}
```

## 확인하기

- [ ] 끝냈다가 다시 실행하면 항목이 그대로 있다.
- [ ] 저장하고 읽기를 두 번 반복해도 내용이 늘거나 바뀌지 않는다.
- [ ] 띄어쓰기가 있는 memo가 잘리지 않는다.
- [ ] file에 잘못된 줄이 있어도 나머지는 읽고, 몇 줄을 건너뛰었는지 알려 준다.
- [ ] `2026-02-30`은 추가할 수 없다.

저장 file은 프로그램을 **실행한 폴더**에 생긴다.

## 더 해 보기

- 25장을 배운 뒤 `ParseLine`, `Load`, `Save`의 test를 작성한다.
- 임시 file에 먼저 저장한 뒤 이름을 바꾼다. 저장 중에 꺼져도 원래 file이 남는다.
